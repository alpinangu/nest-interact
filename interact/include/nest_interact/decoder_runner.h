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