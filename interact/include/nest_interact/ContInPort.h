#ifndef CONT_IN_PORT_H
#define CONT_IN_PORT_H

// C++ includes:
#include <mpi.h>

// Includes from nest_interact:
#include <nest_interact.h>

#define DEBUG_OUTPUT false

/**
 * Implements the imcoming MUSIC continuous port.
 */
class ContInPort
{
public:
  void init( nest_interact::Setup* setup, std::string port_name );

  int input_dim = 0; /**< Width of the port | the dimensionality of the input */
  double* data;      /** Data for the current time step. */


private:
  nest_interact::ContInputPort* port;
};

#endif // CONT_IN_PORT_H
