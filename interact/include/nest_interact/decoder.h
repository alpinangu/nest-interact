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

#ifndef DECODER_H
#define DECODER_H

// C++ includes:
#include <vector>

// Includes from nest_interact:

namespace nest_interact
{

struct DecodedSpike
{
  int id;
  double t;

  DecodedSpike( int id_, double t_ )
    : id( id_ )
    , t( t_ )
  {
  }
};

using DecodedSpikes = std::vector< DecodedSpike >;
using DecodedAction = double;

/**
 * User-defined decoder interface.
 *
 * It converts a list of spikes collected over one decoding window
 * into an action.
 *
 * Convention:
 *   spikes[i].id = event channel / neuron id
 *   spikes[i].t  = spike time in MUSIC simulation seconds
 */
class DecoderHandler
{
public:
  virtual ~DecoderHandler()
  {
  }

  virtual DecodedAction operator()( const DecodedSpikes& spikes ) = 0;
};

} // namespace nest_interact

#endif /* DECODER_H */