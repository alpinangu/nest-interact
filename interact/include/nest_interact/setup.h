/*
 *  This file is part of NEST Interact.
 *  Copyright (C) 2007, 2008, 2009, 2021, 2022 INCF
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

/**
 * @file setup.h
 * @brief Entry point of the NEST Interact C++ API.
 */

#ifndef SETUP_H
#define SETUP_H

// C++ includes:
#include <mpi.h>
#include <string>
#include <vector>

// Includes from nest_interact:
#include <nest_interact/port.h>
#include <nest_interact/index_map.h>
#include <nest_interact/linear_index.h>
#include <nest_interact/cont_data.h>
#include <nest_interact/connector.h>
#include <nest_interact/temporal.h>
#include <nest_interact/configuration.h>

namespace nest_interact {

  /**
   * @brief Default timebase, in seconds.
   *
   * The timebase is the smallest time unit of an application: all
   * simulation times are stored as integer multiples of it. An
   * application can set its own value with the configuration
   * variable `timebase`.
   */
  constexpr double DEFAULT_TIMEBASE = 1e-9;

  class Runtime;

  /**
   * @brief Initializes NEST Interact in one application process.
   *
   * Setup is the first object an application creates. Its constructor
   * initializes MPI unless the application has done so already, reads the configuration that `interact.launch()`
   * passes to every process through the `_INTERACT_CONFIG_`
   * environment variable, and creates the MPI communicator for this
   * application.
   */
  
  class Setup {
    static const char* const configEnvVarName;
    static const char* const opConfigFileName;
    static const char* const opAppLabel;
  public:
    /**
     * @brief Initializes MPI, if needed, and the Setup object.
     *
     * Calls `MPI_Init` unless MPI is initialized already, for example by an
     * application that loads Interact as a plug-in. Runtime::finalize() calls
     * `MPI_Finalize` only if this constructor initialized MPI.
     *
     * @param argc Argument count from `main`, passed on to `MPI_Init`.
     * @param argv Argument vector from `main`, passed on to `MPI_Init`.
     */
    Setup (int& argc, char**& argv);

    /**
     * @brief Like Setup(int&, char**&), but initializes MPI with thread support.
     *
     * Calls `MPI_Init_thread` instead of `MPI_Init`. If MPI is initialized
     * already, @p provided is the level the application initialized it with.
     *
     * @param argc Argument count from `main`.
     * @param argv Argument vector from `main`.
     * @param required Requested thread support level, for example `MPI_THREAD_FUNNELED`.
     * @param[out] provided Thread support level the MPI library provides. 
     *        Setup does not check it; compare it with @p required yourself.
     */
    Setup (int& argc, char**& argv, int required, int* provided);

    /**
     * @brief Releases the configuration and connection data.
     *
     * Called by the Runtime constructor. Applications do not delete
     * a Setup themselves.
     */
    ~Setup ();

    /**
     * @brief Returns the MPI communicator of this application.
     *
     * It contains only this application's processes.
     * Use it instead of `MPI_COMM_WORLD`, which spans every application that `interact.launch()` started.
     */
    MPI_Comm communicator ();

    bool config (std::string var, std::string* result);

    bool config (std::string var, int* result);

    bool config (std::string var, double* result);

    bool config (std::string var, bool* result);

    ContInputPort* publishContInput (std::string identifier);

    ContOutputPort* publishContOutput (std::string identifier);

    EventInputPort* publishEventInput (std::string identifier);

    EventOutputPort* publishEventOutput (std::string identifier);

    MessageInputPort* publishMessageInput (std::string identifier);

    MessageOutputPort* publishMessageOutput (std::string identifier);

  private:
    MPI_Comm comm;                              ///< Communicator of this application.
    Configuration* config_;                     ///< Parsed launcher configuration.
    std::vector<Port*> ports_;                  ///< Port pointers registered by Port::Port() through Setup::addPort() and copied by Runtime.
    std::vector<Connection*>* connections_;     ///< Connections registered by InputPort::mapImpl() and OutputPort::mapImpl() through Setup::addConnection() and deleted by Setup.
    TemporalNegotiator* temporalNegotiator_;    ///< Used by Runtime to agree on timing between applications.
    double timebase_;                           ///< Smallest time unit, in seconds.
    bool initializedMPI_;                       ///< Whether this Setup initialized MPI, so that Runtime::finalize() finalizes it.
    static bool isInstantiated_;                ///< Prevents a second Setup in the same process.

    friend class Runtime;
    friend class Port;
    friend class OutputPort;
    friend class InputPort;
    friend class TemporalNegotiator;
    friend class ApplicationNode;
    
    double timebase () { return timebase_; }

    void init (int& argc, char**& argv);

    nest_interact::ConnectivityInfo* portConnectivity (const std::string localName);

    nest_interact::ApplicationMap* applicationMap ();

    int applicationColor();

    std::string applicationName();

    int leader ();

    int nProcs ();

    nest_interact::ConnectivityInfo::PortDirection
    portDirection (const std::string localName);

    int portWidth (const std::string localName);

    nest_interact::PortConnectorInfo portConnections (const std::string localName);

    std::vector<Port*>* ports ()
    {
      return &ports_;
    }    

    void addPort (Port* p);
    
    std::vector<Connection*>* connections ()
    {
      return connections_;
    }
    
    void addConnection (Connection* c);

    TemporalNegotiator* temporalNegotiator () { return temporalNegotiator_; }
    
    void errorChecks ();

    bool launchedWithExec (std::string &configStr);

    bool launchedMPMD (int argc, char** argv, std::string& config);

    void loadConfigFile (std::string filename, std::string &result);

    bool getOption (int argc, char** argv, std::string option, std::string& result);

  };
  
} // namespace nest_interact

#endif /* SETUP_H */

