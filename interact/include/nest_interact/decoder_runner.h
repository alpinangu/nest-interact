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

#ifndef DECODER_RUNNER_H
#define DECODER_RUNNER_H

// C++ includes:
#include <mpi.h>
#include <nest_interact.h>

// Includes from nest_interact:
#include <nest_interact/decoder.h>
#include <nest_interact/ContOutPort.h>
#include <nest_interact/EventInPort.h>

namespace nest_interact
{

class DecoderRunner
{
public:
  DecoderRunner( DecoderHandler* handler );
  void run( int argc, char** argv );

private:
  void init( int argc, char** argv );
  void run_loop();
  void finalize();
  void tick();
  long tick_count;
  int period;

  DecoderHandler* handler_; // borrowed; do not delete
  nest_interact::DecodedSpikes window_spikes;

  nest_interact::Setup* setup;
  nest_interact::Runtime* runtime;
  double stoptime;
  double timestep;
  MPI_Comm comm;
  ContOutPort* port_out;
  EventInPort* port_in;
};

} // namespace nest_interact

#endif /* DECODER_RUNNER_H */