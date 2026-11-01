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

#include <nest_interact/EventOutPort.h>

void
EventOutPort::init( nest_interact::Setup* setup, std::string port_name )
{

  port = setup->publishEventOutput( port_name );

  // get dimensions of data
  if ( port->hasWidth() )
  {
    output_dim = port->width();
  }
  else
  {
    std::cout << "ERROR: Port-width not defined" << std::endl;
    std::exit( -1 );
  }

  // map linear index to event out port
  nest_interact::LinearIndex l_index( 0, output_dim );
  port->map( &l_index, nest_interact::Index::GLOBAL, 1 );
}

void
EventOutPort::send( int n, double t )
{

  // std::cout << "neuron is " << n << "time is " << t << std::endl;
  port->insertEvent( t, nest_interact::GlobalIndex( n ) );
}
