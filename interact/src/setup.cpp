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

#include <nest_interact/setup.h>

#include <nest_interact/mpi_utils.h>
#include <nest_interact/runtime.h>
#include <nest_interact/parse.h>
#include <nest_interact/error.h>
#include <nest_interact/ioutils.h>

#include <strings.h>
#include <fstream>

namespace nest_interact {

  bool Setup::isInstantiated_ = false;
  static std::string err_MPI_Init = "MPI_Init was called before the Setup constructor";
  const char* const Setup::opConfigFileName = "--music-config";
  const char* const Setup::opAppLabel = "--app-label";

  Setup::Setup (int& argc, char**& argv)
    : argc_ (argc), argv_ (argv)
  {
    checkInstantiatedOnce (isInstantiated_, "Setup");
    if (mpi_is_initialized ())
      errorRank (err_MPI_Init);
    maybeProcessMusicArgv (argc, argv);
    MPI_Init(&argc, &argv);

    init(argc, argv);

  }

  Setup::Setup (int& argc, char**& argv, int required, int* provided)
    : argc_ (argc), argv_ (argv)
  {
    checkInstantiatedOnce (isInstantiated_, "Setup");
    if (mpi_is_initialized ())
      errorRank (err_MPI_Init);
    MPI_Init_thread (&argc, &argv, required, provided);
    init (argc, argv);
  }


  Setup::~Setup ()
    {
      for (std::vector<Port*>::iterator i = ports_.begin ();
           i != ports_.end ();
           ++i)
        (*i)->setupCleanup ();

      if (launchedByMusic ())
        delete temporalNegotiator_;

      // delete connection objects
      for (std::vector<Connection*>::iterator i = connections_->begin ();
           i != connections_->end ();
           ++i)
        delete *i;

      delete connections_;

      delete config_;

      isInstantiated_ = false;
    }

  void
  Setup::init (int& argc, char**& argv)
  {
    int myRank = mpi_get_rank(MPI_COMM_WORLD);
    std::string config = "";
    launchedByMusic_ = false;
    postponeSetup_ = false;

    if (launchedWithExec(config))
    {
      assert(config.length() > 0);
      launchedByMusic_ = true;
      if (!config.compare (0, 8, "POSTPONE"))
      {
        postponeSetup_ = true;
        std::istringstream in (config);
        IOUtils::read (in); // POSTPONE
        in.ignore (); // delim
        std::string colorString = IOUtils::read (in);
        color_ = atoi (colorString.c_str ());
      }
      else
        config_ = new Configuration(config);
    }
    else
      config_ = new Configuration ();


    connections_ = new std::vector<Connection*>; // destroyed by runtime
    if (launchedByMusic())
    {
      // launched by the music utility
      if (!postponeSetup_)
      {
        fullInit ();
        //argc = argc_;
        //argv = argv_;
      }
      MPI_Comm_split(MPI_COMM_WORLD, postponeSetup_ ? color_ : config_->Color (), myRank, &comm);
      }
    else
    {
      // launched with mpirun
      comm = MPI_COMM_WORLD;
      timebase_ = MUSIC_DEFAULT_TIMEBASE;
    }
  }

  bool
  Setup::launchedWithExec (std::string &result)
  {
    char* res = getenv(Configuration::configEnvVarName);
    if (res != NULL)
    {
      result.assign(res);
      return true;
    }
    else
      return false;
  }

  void
  Setup::maybeProcessMusicArgv (int& argc, char**& argv)
  {
    char* MUSIC_ARGV = getenv ("MUSIC_ARGV");
    if (MUSIC_ARGV != NULL)
    {
	    std::string cmd;
	    std::string argstring;
	    char* s = index(MUSIC_ARGV, ' ');
	    if (s == NULL)
	    {
	      cmd = std::string (MUSIC_ARGV);
	      argstring = "";
	    }
	    else
	    {
	      cmd = std::string (MUSIC_ARGV, s - MUSIC_ARGV);
	      argstring = std::string (s + 1);
	    }
	    argv = parseArgs(cmd, argstring, &argc);
    }
  }


  void
  Setup::maybePostponedSetup ()
  {
    if (postponeSetup_)
      {
	postponeSetup_ = false;
	std::string config = "";
	launchedWithExec (config);
	config_ = new Configuration (config);
	fullInit ();
      }
  }


  void
  Setup::errorChecks ()
  {
    nest_interact::ApplicationMap* apps = applicationMap ();
    int nRequestedProc = apps->nProcesses ();
    int nMPIProc = mpi_get_comm_size (MPI_COMM_WORLD);
    if (nMPIProc != nRequestedProc)
      {
	std::ostringstream msg;
	msg << "configuration file specifies " << nRequestedProc
	    << " MPI processes but MUSIC was given " << nMPIProc
	    << std::endl;
	error0 (msg.str ());
      }
  }


  void
  Setup::fullInit ()
  {
    errorChecks();
    // a:timebase is what this application wants to use as the smallest time unit.
    if (!config("timebase", &timebase_))
      timebase_ = MUSIC_DEFAULT_TIMEBASE;	       // default timebase
    string binary;
    // a: binary is the path or the name of the executalbe
    config_->lookup("binary", &binary);
    string args;
    // a:args are the command-line arguments specific to that binary/application.
    config_->lookup("args", &args);
    /*
    a:  Example:
          binary=./send.py
          args= --option -o somefile
    */

    //argv_ = parseArgs(binary, args, &argc_);
    // a:but we need a shared clock for communication
    temporalNegotiator_ = new TemporalNegotiator (this);
  }
  

  bool
  Setup::launchedByMusic ()
  {
    return launchedByMusic_;
  }

  
  MPI_Comm
  Setup::communicator ()
  {
    return comm;
  }


  nest_interact::ConnectivityInfo*
  Setup::portConnectivity (const std::string localName)
  {
    return config_->connectivityMap()->info(localName);
  }


  nest_interact::ApplicationMap*
  Setup::applicationMap ()
  {
    return config_->applications ();
  }


  int
  Setup::applicationColor ()
  {
	  return config_->Color();
  }


  std::string
  Setup::applicationName()
  {
    return config_->Name();
  }


  int
  Setup::leader ()
  {
    return config_->Leader ();
  }


  int
  Setup::nProcs ()
  {
    return mpi_get_comm_size (comm);
  }


  nest_interact::ConnectivityInfo::PortDirection
  Setup::portDirection (const std::string localName)
  {
    return config_->connectivityMap()->direction(localName);
  }


  int
  Setup::portWidth (const std::string localName)
  {
    return config_->connectivityMap ()->width(localName);
  }


  nest_interact::PortConnectorInfo
  Setup::portConnections (const std::string localName)
  {
    return config_->connectivityMap ()->connections(localName);
  }


  bool
  Setup::config (string var, string* result)
  {
    return config_->lookup (var, result);
  }

  
  bool
  Setup::config (string var, int* result)
  {
    return config_->lookup (var, result);
  }

  
  bool
  Setup::config (string var, double* result)
  {
    return config_->lookup (var, result);
  }


  bool
  Setup::config (string var, bool* result)
  {
    return config_->lookup (var, result);
  }

  
  ContInputPort*
  Setup::publishContInput (std::string identifier)
  {
    return new ContInputPort (this, identifier);
  }


  ContOutputPort*
  Setup::publishContOutput (std::string identifier)
  {
    return new ContOutputPort (this, identifier);
  }


  EventInputPort*
  Setup::publishEventInput (std::string identifier)
  {
    return new EventInputPort (this, identifier);
  }


  EventOutputPort*
  Setup::publishEventOutput (std::string identifier)
  {
    return new EventOutputPort (this, identifier);
  }

  
  MessageInputPort*
  Setup::publishMessageInput (std::string identifier)
  {
    return new MessageInputPort (this, identifier);
  }


  MessageOutputPort*
  Setup::publishMessageOutput (std::string identifier)
  {
    return new MessageOutputPort (this, identifier);
  }

  
  void Setup::addPort (Port* p)
  {
    ports_.push_back (p);
  }

  
  void Setup::addConnection (Connection* c)
  {
    connections_->push_back (c);
  }

} //namespace nest_interact