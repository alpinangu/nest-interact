/*
 *  This file is part of NEST Interact.
 *  Copyright (C) 2007, 2008, 2009, 2022 INCF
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

#ifndef RUNTIME_H
#define RUNTIME_H

// C++ includes:
#include <mpi.h>
#include <vector>

// Includes from nest_interact:
#include <nest_interact/setup.h>
#include <nest_interact/port.h>
#include <nest_interact/clock.h>
#include <nest_interact/connector.h>
#include <nest_interact/scheduler.h>
#include <nest_interact/scheduler_agent.h>


namespace nest_interact
{

  /*
   * This is the Runtime object in the MUSIC API
   *
   * It is documented in section 4.4 of the MUSIC manual
   */

  class Runtime
  {
  public:
    Runtime (Setup* s, double h);
    ~Runtime ();

    MPI_Comm
    communicator ();

    /// Ends the run; calls `MPI_Finalize` if Setup initialized MPI.
    void
    finalize ();
    void
    tick ();
    double
    time ();

  private:
    Clock localTime;
    //Clock nextComm;
    std::string app_name;
    int leader_;
    std::vector<std::pair<double, Connector *> > schedule;
    MPI_Comm comm;
    std::vector<Port*> ports;
    std::vector<TickingPort*> tickingPorts;
    std::vector<Connector*> connectors;
    std::vector<PostCommunicationConnector*> postCommunication;
    std::vector<PreCommunicationConnector*> preCommunication;
    Scheduler *scheduler;
    std::vector<SchedulerAgent*> sAgents;
    MulticommAgent* mAgent;
    bool finalizeMPI_;  // whether Setup initialized MPI
    static bool isInstantiated_;

    typedef std::vector<Connection*> Connections;
    bool needsMultiCommunication ();
    void
    takeTickingPorts (Setup* s);
    void
    connectToPeers (Connections* connections);
    void
    specializeConnectors (Connections* connections);
    void
    spatialNegotiation ();
    void
    takePreCommunicators ();
    void
    takePostCommunicators ();
    void
    buildTables (Setup* s);
    void
    temporalNegotiation (Setup* s, Connections* connections);
    void
    initialize (Setup* s);
  };

} // namespace nest_interact

#endif /* RUNTIME_H */
