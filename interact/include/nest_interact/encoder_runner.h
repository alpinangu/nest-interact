#ifndef ENCODER_RUNNER_H
#define ENCODER_RUNNER_H

// C++ includes:
#include <mpi.h>

// Includes from nest_interact:
#include <nest_interact.h>
#include <nest_interact/encoder.h>
#include <nest_interact/ContInPort.h>
#include <nest_interact/EventOutPort.h>

namespace nest_interact
{

class EncoderRunner
{
public:
  EncoderRunner( EncoderHandler* handler );
  void run( int argc, char** argv );

private:
  void init( int argc, char** argv );
  void run_loop();
  void finalize();
  void tick();
  void set_input_spiketrain( const EncodedSpikeTrains& trains );
  long tick_count;

  EncoderHandler* handler_; // borrowed; do not delete

  nest_interact::Setup* setup;
  nest_interact::Runtime* runtime;
  double stoptime;
  double timestep;
  MPI_Comm comm;
  ContInPort* port_in;
  EventOutPort* port_out;
};

} // namespace nest_interact

#endif // ENCODER_RUNNER_H
