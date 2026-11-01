/*
 *  This file is part of NEST Interact.
 *  Copyright (C) 2012, 2022 INCF
 *  Copyright (C) 2026 The NEST Initiative
 *
 *  This file is derived from MUSIC (https://github.com/INCF/MUSIC).
 *  Modified by The NEST Initiative in 2026
 * 
 *  NEST Interact is free software: you can redistribute it and/or modify it under
 *  the terms of the GNU General Public License as published by the Free
 *  Software Foundation, either version 3 of the License, or (at your option)
 *  any later version.
 *
 *  NEST Interact is distributed in the hope that it will be useful, but WITHOUT ANY
 *  WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS
 *  FOR A PARTICULAR PURPOSE. See the GNU General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License along
 *  with NEST Interact. If not, see <https://www.gnu.org/licenses/>.
 */

#include <nest_interact/scheduler.h>
#include <nest_interact/scheduler_agent.h>
#include <nest_interact/debug.h>

#include <cmath>
#include <iostream>
#include <set>
#include <climits>

#ifdef MUSIC_DEBUG
#include <cstdlib>
#endif

namespace nest_interact
{

  Scheduler::Scheduler (MPI_Comm comm, int leader) :
      nodes (NULL), appl_data_ (NULL), conn_data_ (NULL)
  {
    comm_ = comm;
    leader_ = leader;
  }


  Scheduler::~Scheduler ()
  {
    if (nodes != NULL)
      delete nodes;
    if (appl_data_ != NULL)
      delete[] appl_data_;
    if (conn_data_ != NULL)
      delete[] conn_data_;
  }


  void
  Scheduler::initialize (TemporalNegotiatorGraph *appl_graph,
      std::vector<Connector*>& connectors)
  {

    nodes = new SGraph (appl_graph->local_node_color (), appl_graph->nNodes (),
        appl_graph->getNConnections ());

    setApplications (appl_graph);

    setConnections (appl_graph, connectors);

    color_ = appl_graph->local_node_color ();

    iter_node = nodes->begin ();
    iter_conn = 0;

    pushForward ();

    std::vector<SchedulerAgent *>::iterator agent;
    for (agent = agents_.begin(); agent != agents_.end(); agent++)
      (*agent)->initialize(connectors);

    initializeAgentState ();

  }


  void
  Scheduler::setAgent (SchedulerAgent* agent)
  {
    agents_.push_back (agent);
  }


  void
  Scheduler::initializeAgentState ()
  {
    cur_agent_ = agents_.begin ();
  }


  AEdge<Scheduler::SApplData, Scheduler::SConnData>
  Scheduler::pushForward ()
  {
    while (true)
      {
        for (; iter_node < nodes->end (); iter_node++)
          {
            if (iter_conn == 0)
              iter_conn = (*iter_node).begin_o ();
            else
              {
                advanceConnection ( (**iter_conn).data ());
                ++iter_conn;
              }
            for (; iter_conn < (*iter_node).end_o (); iter_conn++)
              {

                //do we have data ready to be sent?
                if ( (*iter_conn)->data ().nextSend
                    <= (*iter_conn)->pre ().data ().localTime
                    && (*iter_conn)->data ().nextReceive
                        == (*iter_conn)->post ().data ().localTime)
                  {
                    last_sconn_ = * (*iter_conn);

                    last_sconn_.data ().postponeNextSend (
                        (*iter_conn)->pre ().data ().localTime);

                    return last_sconn_;
                  }
              }

            iter_conn = 0;
          }


        for (iter_node = nodes->begin (); iter_node < nodes->end ();
            iter_node++)
          {
            Clock next_recv = nextApplicationReceive (*iter_node);
            if ((*iter_node).data ().localTime < next_recv)
              (*iter_node).data ().localTime.tick ();
          }
        iter_node = nodes->begin ();

      }
  }

  void
  Scheduler::reset (int color)
  {
    if (color < 0)
      color = nodes->local_node_color ();
    color_ = color;
    reset ();
    nodes->setTempColor (color);
    std::vector<SConnection> path;
    nodes->depthFirst (nodes->at (color), path);

    cur_agent_ = agents_.begin ();
    iter_node = nodes->begin ();
    iter_conn = 0;
    pushForward ();

  }


  void
  Scheduler::reset ()
  {
    nodes->reset ();
    for (SGraph::iterator n = nodes->begin (); n < nodes->end (); n++)
      {
        (*n).data ().localTime.reset ();
        for (SNode::edge_iterator e = (*n).begin_o (); e < (*n).end_o (); e++)
          {
            (*e)->data ().reset ();
            advanceConnection ( (**e).data ());
          }
      }
  }


  void
  Scheduler::tick (Clock& localTime)
  {
    // tick is done when at least one of the agent will schedule the future communication
    // next tick will start from the last successful agent
    // this algorithm is based on temporally ordered SConnections
    bool done = false;

    for (; !done; cur_agent_++)
      {
        if (cur_agent_ == agents_.end ())
          cur_agent_ = agents_.begin ();

        if ( (*cur_agent_)->tick (localTime))
          done = true;
      }
  }


  void
  Scheduler::finalize (Clock& localTime, std::vector<Connector*>& connectors)
  {
    /* remedius
     * set of receiver port codes that still has to be finalized
     */

    std::set<int> cnn_ports;
    for (std::vector<Connector*>::iterator c = connectors.begin ();
        c != connectors.end (); ++c)
        {
          cnn_ports.insert ( (*c)->receiverPortCode ());
        }

    for (; !cnn_ports.empty (); cur_agent_++)
      {
        if (cur_agent_ == agents_.end ())
          cur_agent_ = agents_.begin ();
        (*cur_agent_)->finalize (cnn_ports);
      }
  }


  Clock
  Scheduler::nextApplicationReceive (SNode &node)
  {
    SNode::edge_iterator in_conn;
    Clock nextTime;
    nextTime.set(ClockState(LLONG_MAX));
    for (in_conn = node.begin_i (); in_conn < node.end_i (); ++in_conn)
      {
        SConnData &data = (*in_conn)->data ();
        if (data.nextReceive < nextTime)
          nextTime = data.nextReceive;
      }
    return nextTime;
  }


  void
  Scheduler::advanceConnection (SConnData &data)
  {
    advanceConnectionClocks (data);
    Clock r = data.nextReceive;
    Clock s = data.nextSend;
    advanceConnectionClocks (data);
    while (data.nextReceive == r)
      {
        s = data.nextSend;
        advanceConnectionClocks (data);
      }
    data.nextReceive = r;
    data.nextSend = s;
    MUSIC_LOG0 (pre_id << "->"<<post_id << "::"<<nextSend_.time () << "::" << nextReceive_.time ());
  }


  void
  Scheduler::advanceConnectionClocks (SConnData &data)
  {
    ClockState limit = (data.nextSend.integerTime () + data.descr.accLatency
        - data.nextReceive.tickInterval ());
    while (data.nextReceive.integerTime () <= limit)
      data.nextReceive.tick ();
    data.nextSend.ticks (data.descr.maxBuffered + 1);
  }


  void
  Scheduler::setApplications (TemporalNegotiatorGraph *appl_graph)
  {
    appl_data_ = new SApplData[appl_graph->nNodes ()];
    int i = 0;
    TemporalNegotiatorGraph::iterator it;
    for (it = appl_graph->begin (); it < appl_graph->end (); ++it, ++i)
      {
        appl_data_[i].color = (*it).data ().color;
        appl_data_[i].leader = (*it).data ().leader;
        appl_data_[i].nProcs = (*it).data ().nProcs;
        appl_data_[i].localTime.configure ( (*it).data ().timebase,
            (*it).data ().tickInterval);
        nodes->addNode (
            SNode ( (*it).data ().nOutConnections, (*it).data ().nInConnections,
                appl_data_[i]), (*it).data ().color);
      }

  }


  void
  Scheduler::setConnections (TemporalNegotiatorGraph *appl_graph,
      std::vector<Connector*>& connectors)
  {
    conn_data_ = new SConnData[appl_graph->getNConnections ()];
    int k = 0;
    SGraph::iterator inode;
    for (inode = nodes->begin (); inode < nodes->end (); inode++)
      {
        TemporalNegotiationData &data =
            appl_graph->at ( (*inode).data ().color).data ();
        for (int i = 0; i < data.nOutConnections; ++i)
          {
            Connector *connector;
            bool foundLocalConnector = false;
            ConnectionDescriptor &descr = data.connection[i];
            SNode &pre = *inode;
            SNode &post = nodes->at (descr.remoteNode);

            for (std::vector<Connector*>::iterator c = connectors.begin ();
                c != connectors.end (); ++c)
              {
                if (descr.receiverPort == (*c)->receiverPortCode ())
                  {
                    foundLocalConnector = true;
                    connector = *c;
                    (*c)->setInterpolate (descr.interpolate);
                    (*c)->setLatency (descr.accLatency);
                    (*c)->initialize ();
                    break;
                  }
              }
            if (!foundLocalConnector)
              {
                if (descr.multiComm)
                  connector = new ProxyConnector (pre.data ().color,
                      pre.data ().leader, pre.data ().nProcs,
                      post.data ().color, post.data ().leader,
                      post.data ().nProcs);
                else
                  connector = new ProxyConnector ();
              }

            conn_data_[k].descr = descr;
            conn_data_[k].connector = connector;
            conn_data_[k].nextSend.configure (pre.data ().localTime.timebase (),
                pre.data ().localTime.tickInterval ());
            conn_data_[k].nextReceive.configure (
                post.data ().localTime.timebase (),
                post.data ().localTime.tickInterval ());
            SConnection &edge = nodes->addEdge (
                SConnection (pre, post, conn_data_[k++]));

            advanceConnection (edge.data ());

          }
      }

  }


  void
  Scheduler::SGraph::handleLoop (SNode &x, std::vector<SConnection> & path)
  {
    if (&x == &nodes_[tmp_color_])
      {
        // Mark connections on path as loop connected to self_node
        for (std::vector<SConnection>::iterator c = path.begin ();
            c != path.end (); ++c)
          (*c).data ().isLoopConnected = true;
      }
  }

} // namespace nest_interact