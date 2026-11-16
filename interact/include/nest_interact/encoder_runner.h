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

#ifndef ENCODER_RUNNER_H
#define ENCODER_RUNNER_H

// C++ includes:
#include <mpi.h>

// Includes from nest_interact:
#include <nest_interact.h>
#include <nest_interact/encoder.h>
#include <nest_interact/ContInPort.h>
#include <nest_interact/EventOutPort.h>

namespace nest_interact
{

class EncoderRunner
{
public:
  EncoderRunner( EncoderHandler* handler );
  void run( int argc, char** argv );

private:
  void init( int argc, char** argv );
  void run_loop();
  void finalize();
  void tick();
  void set_input_spiketrain( const EncodedSpikeTrains& trains );
  long tick_count;
  int period;

  EncoderHandler* handler_; // borrowed; do not delete

  nest_interact::Setup* setup;
  nest_interact::Runtime* runtime;
  double stoptime;
  double timestep;
  MPI_Comm comm;
  ContInPort* port_in;
  EventOutPort* port_out;
};

} // namespace nest_interact

#endif // ENCODER_RUNNER_H
