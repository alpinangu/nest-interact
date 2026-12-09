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


#include <string>
#include <cstring>
#include <sstream>
#include <fstream>
#include <cstdlib>
#include <mpi.h>

#include <nest_interact/mpidep.h>

#if defined(OMPI_MAJOR_VERSION)
#define OPENMPI
#elif defined(HAVE_MPICH2) || defined(MPICH_VERSION)
// MPICH >= 2 (and its derivatives) define MPICH_VERSION and pass the rank in PMI_RANK
#define MPICH2
#else
#define MPICH
#endif


/*
 * Predict the local MPI process rank before having called MPI_Init
 *
 * MPI implementations typically passes meta information either through
 * argc and argv (MPICH) or through the environment (OpenMPI).
 *
 * return -1 on failure
 */ 

int
getRank(int argc, char* argv[])
{
#ifdef OPENMPI
    char* vpid = std::getenv("OMPI_MCA_ns_nds_vpid");
    if (vpid == NULL)
        vpid = std::getenv("OMPI_COMM_WORLD_RANK");
    if (vpid == NULL)
        return -1;

    std::istringstream iss(vpid);
    int rank;
    iss >> rank;
    return rank;

#elif defined(MPICH2)
    char* pmi_rank = std::getenv("PMI_RANK");
    if (pmi_rank == NULL)
        return -1;

    int rank = std::atoi(pmi_rank);
    return rank < 0 ? -1 : rank;

#else
    int seenP4arg = 0;
    const std::string rankopt = "-p4rmrank";

    for (int i = argc - 2; i > 0; --i)
    {
        if (!strncmp(argv[i], "-p4", 3))
            seenP4arg = 1;

        if (argv[i] == rankopt)
        {
            std::istringstream iss(argv[i + 1]);
            int rank;
            iss >> rank;
            return rank;
        }
    }

    return seenP4arg ? 0 : -1;
#endif
}

//a: fatches the name of the shared directiry from the environment variables and returns it as a string
//a: if non returns HOME
#ifdef MPICH
std::string
getSharedDir ()
{
  std::ostringstream dirname;
  char* musicSharedDir = std::getenv ("MUSIC_SHARED_DIR");
  if (musicSharedDir)
    dirname << musicSharedDir;
  else
    {
      char* home = std::getenv ("HOME");
      dirname << home;
    }
  return dirname.str ();
}
#endif

//a: It returns the first non-option argument, which is the config file
std::string
getFirstArg (int argc, char** argv)
{
  for (int i = 1; i < argc; ++i)
    if (*argv[i] != '-') // skip options
      return argv[i];
  return "";
}


/*
 * Retrieve first argument (the name of the music configuration file)
 * given to the music utility.
 *
 * Be robust against rank == -1 (which occurs when getRank fails).
 */
//a: It opens the config file for reading and
//a: returns a pointer to the opened file stream.
std::istream*
getConfig (int rank, int argc, char** argv)
{
#ifdef MPICH
  //a: opens a file in the shared directory and writes the first argument there
  std::ostringstream fname;
  fname << getSharedDir () << "/.musicconf";
  std::string confname;
  if (rank == 0)
    {
      std::ofstream f (fname.str ().c_str ());
      confname = getFirstArg (argc, argv);
      f << confname;
    }
  else if (rank > 0)
    {
      std::ifstream f (fname.str ().c_str ());
      f >> confname;
    }
  else // rank == -1
    confname = getFirstArg (argc, argv);
  return new std::ifstream (confname.c_str ());
#else
  return new std::ifstream (getFirstArg (argc, argv).c_str ());
#endif

} //namespace nest_interact