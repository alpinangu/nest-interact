/*
 *  This file is part of NEST Interact.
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

#ifndef MN_SCHEDULER_AGENT_H
#define MN_SCHEDULER_AGENT_H

//#include "music/music-config.hh"
#include <nest_interact/scheduler.h>
#include <nest_interact/multibuffer.h>

namespace nest_interact
{
  class Scheduler;
  typedef std::pair<Scheduler::SConnection, Scheduler::SConnData> SConnectionP;
  typedef std::vector< SConnectionP > SConnectionPV;


  class SchedulerAgent
  {
  protected:
    Scheduler *scheduler_;
    SchedulerAgent (Scheduler *scheduler);


    class CommObject
    {
    public:
      CommObject ()
      {
        time.set(ClockState(-1.0));
      }
      ;


      CommObject (Clock time_) :
        time (time_)
      {
      }
      ;


      virtual
      ~CommObject ()
      {
      }


      Clock time;


      void
      reset ()
      {
        time.set(ClockState(-1.0));
      }


      bool
      empty ()
      {
        return time.integerTime() < 0;
      }
    };


    virtual bool
    fillSchedule () = 0;

  public:
    virtual
    ~SchedulerAgent ()
    {
    }
    ;


    virtual void
    initialize (std::vector<Connector*>& connectors)=0;


    virtual bool
    tick (Clock& localTime)=0;

#if 0
    virtual void
    preFinalize (std::set<int> &cnn_ports)
    {
    }
    ;
#endif

    virtual void
    finalize (std::set<int> &cnn_ports) = 0;
  };


  class MulticommAgent : public virtual SchedulerAgent
  {
    static const int N_PLANNING_CYCLES = 100;

    std::map<int, Clock> commTimes;
    int rNodes;
    Clock time_;
    MultiBuffer* multiBuffer_;
    std::vector<MultiConnector*> multiConnectors;


    class Filter1
    {
      MulticommAgent &multCommObj_;
    public:

      Filter1 (MulticommAgent &multCommObj);

      bool
      operator() (SConnectionP &conn);
    };


    class Filter2
    {
      MulticommAgent &multCommObj_;

    public:
      Filter2 (MulticommAgent &multCommObj);

      bool
      operator() (SConnectionP &conn);
    };


    class MultiCommObject : public CommObject
    {
    private:
      unsigned int multiId_;
      unsigned int proxyId_;

    public:
      MultiCommObject (Clock time_, unsigned int multiId, unsigned int proxyId) :
          CommObject (time_), multiId_ (multiId), proxyId_ (proxyId)
      {
      }
      ;

      unsigned int
      multiId () const
      {
        return multiId_;
      }


      unsigned int
      proxyId () const
      {
        return proxyId_;
      }
    };


    std::vector<MultiCommObject> schedule;

  public:

    MulticommAgent (Scheduler *scheduler);

    ~MulticommAgent ();

    void initialize (std::vector<Connector*>& connectors);

#if 0
    void
    createMultiConnectors (Clock& localTime, MPI_Comm comm, int leader,
        std::vector<Connector*>& connectors);


    bool create (Clock& localTime);
#endif

    bool tick (Clock& localTime);

#if 0
    void preFinalize (std::set<int> &cnn_ports);
#endif
    void finalize (std::set<int> &cnn_ports);

  private:
    std::vector<bool>* multiProxies;

    std::vector<Connector*>
    connectorsFromMultiId (unsigned int multiId);

    bool
    fillSchedule ();

    void
    NextMultiConnection (SConnectionPV &candidates);

    void
    scheduleMulticonn (Clock &time, SConnectionPV::iterator first,
        SConnectionPV::iterator last);

    friend class Filter1;
    friend class Filter2;
    Filter1 *filter1;
    Filter2 *filter2;
  };


  class UnicommAgent : public virtual SchedulerAgent
  {
    class UniCommObject : public CommObject
    {
    public:
      Connector *connector;
      UniCommObject () :
          CommObject ()
      {
      }
      ;


      UniCommObject (Clock time_, Connector *connector_) :
          CommObject (time_), connector (connector_)
      {
      }
      ;
    };


    UniCommObject schedule;

    bool
    fillSchedule ();

  public:
    UnicommAgent (Scheduler *scheduler);

    ~UnicommAgent ()
    {
    }
    ;


    void
    initialize (std::vector<Connector*>& connectors)
    {
    }
    ;

    bool
    tick (Clock& localTime);

    void
    finalize (std::set<int> &cnn_ports);
  };


  class DummyAgent : public SchedulerAgent
  {

  protected:
    bool
    fillSchedule ()
    {
      return true;
    }

  public:
    DummyAgent (Scheduler* scheduler) :
        SchedulerAgent (scheduler)
    {
    }


    void
    initialize (std::vector<Connector*>& connectors)
    {
    }


    bool
    tick (Clock& localTime)
    {
      return true;
    }


    void
    finalize (std::set<int> &cnn_ports)
    {
    }
  };
}
#endif

