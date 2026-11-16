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

#include <nest_interact/encoder_runner.h>

#include <cstdlib>
#include <iostream>

namespace nest_interact
{

EncoderRunner::EncoderRunner( EncoderHandler* handler )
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
  port_in = new ContInPort();
  port_out = new EventOutPort();
}

void
EncoderRunner::run( int argc, char** argv )
{
  init( argc, argv );
  run_loop();
  finalize();
}

void
EncoderRunner::init( int argc, char** argv )
{
  setup = new nest_interact::Setup( argc, argv );

  setup->config( "stoptime", &stoptime );
  setup->config( "timestep", &timestep );
  setup->config( "period", &period );

  comm = setup->communicator();

  if ( period <= 0 )
  {
    std::cout << "ERROR: period must be a positive integer, (received " << period << ")" << std::endl;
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
EncoderRunner::run_loop()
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
EncoderRunner::tick()
{
  if ( ( tick_count + 1 ) % period != 0 )
  {
    return;
  }

  EncodedSpikeTrains trains = ( *handler_ )( port_in->data, static_cast< std::size_t >( port_in->input_dim ) );

  set_input_spiketrain( trains );
}

void
EncoderRunner::set_input_spiketrain( const EncodedSpikeTrains& trains )
{
  for ( std::size_t channel = 0; channel < trains.size(); ++channel )
  {
    for ( double time_stamp_offset : trains[ channel ] )
    {
      port_out->send( static_cast< int >( channel ), runtime->time() + time_stamp_offset );
    }
  }
}

void
EncoderRunner::finalize()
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
