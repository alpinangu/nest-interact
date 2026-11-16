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

#include <nest_interact/decoder_runner.h>

#include <cstdlib>
#include <iostream>

namespace nest_interact
{

DecoderRunner::DecoderRunner( DecoderHandler* handler )
  : handler_( handler )
  , setup( nullptr )
  , runtime( nullptr )
  , stoptime( 0.0 )
  , timestep( 0.0 )
  , comm( MPI_COMM_NULL )
  , port_in( nullptr )
  , port_out( nullptr )
  , tick_count( 0 )
  , period( 200 )
{
  port_out = new ContOutPort();
  port_in = new EventInPort();
}

void
DecoderRunner::run( int argc, char** argv )
{
  init( argc, argv );
  run_loop();
  finalize();
}

void
DecoderRunner::init( int argc, char** argv )
{
  setup = new nest_interact::Setup( argc, argv );

  setup->config( "stoptime", &stoptime );
  setup->config( "timestep", &timestep );
  setup->config( "period", &period );

  comm = setup->communicator();

  if ( period <= 0 )
  {
    std::cout << "ERROR: period must be a positive integer (received " << period << ")" << std::endl;
    MPI_Abort( comm, 1 );
  }

  int nProcesses;
  MPI_Comm_size( comm, &nProcesses );

  if ( nProcesses > 1 )
  {
    std::cout << "ERROR: num processes (np) not equal 1" << std::endl;
    MPI_Abort( comm, 1 );
  }

  port_in->init( setup, "in" );
  port_out->init( setup, "out" );
}

void
DecoderRunner::run_loop()
{
  runtime = new nest_interact::Runtime( setup, timestep );
  tick_count = 0;

  for ( ; runtime->time() < stoptime; )
  {
    tick();
    runtime->tick();
    ++tick_count;
  }
}

void
DecoderRunner::tick()
{
  double next_t = runtime->time() + timestep;

  while ( !port_in->spikes.empty() && port_in->spikes.top().t < next_t )
  {
    int id = port_in->spikes.top().id;
    double t = port_in->spikes.top().t;

    window_spikes.push_back( nest_interact::DecodedSpike( id, t ) );

    port_in->spikes.pop();
  }

  if ( ( tick_count + 1 ) % period != 0 )
  {
    return;
  }
  DecodedAction action = ( *handler_ )( window_spikes );

  port_out->data[ 0 ] = action;

  window_spikes.clear();
}

void
DecoderRunner::finalize()
{
  if ( runtime != nullptr )
  {
    runtime->finalize();
    delete runtime;
    runtime = nullptr;
  }

  delete port_in;
  port_in = nullptr;

  delete port_out;
  port_out = nullptr;
}

} // namespace nest_interact
