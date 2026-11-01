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

#ifndef ENCODER_H
#define ENCODER_H

// C++ includes:
#include <cstddef>
#include <vector>

// Includes from nest_interact:

namespace nest_interact
{

using EncodedSpikeTrains = std::vector< std::vector< double > >;

/**
 * User-defined encoder interface.
 *
 * It only converts an observation into spike-time lists.
 *
 * Convention:
 *   result[channel] = list of spike-time offsets for that channel
 */
class EncoderHandler
{
public:
  virtual ~EncoderHandler()
  {
  }

  virtual EncodedSpikeTrains operator()( const double* observation, std::size_t observation_size ) = 0;
};

} // namespace nest_interact

#endif // ENCODER_H
