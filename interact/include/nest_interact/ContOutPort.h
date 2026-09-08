#ifndef CONT_OUT_PORT_H
#define CONT_OUT_PORT_H

// C++ includes:

// Includes from nest_interact:
#include <nest_interact.h>

/**
 * Implements the outgoing MUSIC continuous port.
 */
class ContOutPort
{
public:
  void init( nest_interact::Setup* setup, char* port_name );

  int output_dim = 0; /* Width of the port */
  double* data;

private:
  nest_interact::ContOutputPort* port;
};

#endif // CONT_OUT_PORT_H
