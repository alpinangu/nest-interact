/*
 *  This file is part of NEST Interact.
 *  Copyright (C) 2026 The NEST Initiative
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

#ifndef CONT_IN_PORT_H
#define CONT_IN_PORT_H

// C++ includes:
#include <mpi.h>

// Includes from nest_interact:
#include <nest_interact.h>

#define DEBUG_OUTPUT false

/**
 * Implements the imcoming MUSIC continuous port.
 */
class ContInPort
{
public:
  void init( nest_interact::Setup* setup, std::string port_name );

  int input_dim = 0; /**< Width of the port | the dimensionality of the input */
  double* data;      /** Data for the current time step. */


private:
  nest_interact::ContInputPort* port;
};

#endif // CONT_IN_PORT_H
