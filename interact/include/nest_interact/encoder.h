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
