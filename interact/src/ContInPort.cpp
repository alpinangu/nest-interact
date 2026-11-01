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

#include <nest_interact/ContInPort.h>

void
ContInPort::init( nest_interact::Setup* setup, std::string port_name )
{

  port = setup->publishContInput( port_name );

  // get dimensions of data
  if ( port->hasWidth() )
  {
    input_dim = port->width();
  }
  else
  {
    std::cout << "ERROR: Port-width not defined" << std::endl;
    std::exit( -1 );
  }

  data = new double[ input_dim ];
  for ( int i = 0; i < input_dim; ++i )
  {
    data[ i ] = 0.;
  }

  // Declare where in memory to put command_data
  nest_interact::ArrayData dmap( data, MPI_DOUBLE, 0, input_dim );
  port->map( &dmap, 0.004, 1, false );
  
} // namespace nest_interact
