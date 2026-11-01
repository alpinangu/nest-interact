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

#ifndef EVENT_IN_PORT_H
#define EVENT_IN_PORT_H

// C++ includes:
#include <queue>

// Includes from nest_interact:
#include <nest_interact.h>


/**
 * Implements the incoming MUSIC event port.
 */
class EventInPort : nest_interact::EventHandlerGlobalIndex
{
public:
  class Event
  {
  public:
    double t;
    int id;
    Event( double t_, int id_ )
      : t( t_ )
      , id( id_ )
    {
    }
    bool
    operator<( const Event& other ) const
    {
      return t > other.t;
    }
  };

  std::priority_queue< Event > spikes;

  void init( nest_interact::Setup* setup, char* port_name );

  int input_dim = 0; /* Width of the port | the dimensionality of the input to the decoder, output from NEST, number of
                        output neurons */
  double* data;

private:
  nest_interact::EventInputPort* port;

  void operator()( double t, nest_interact::GlobalIndex id );
}; // namespace nest_interact

#endif // EVENT_IN_PORT_H
