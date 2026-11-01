/*
 *  This file is part of NEST Interact.
 *  Copyright (C) 2009 INCF
 *  Copyright (C) 2026 The NEST Initiative
 *
 *  This file is derived from MUSIC (https://github.com/INCF/MUSIC).
 *  Modified by The NEST Initiative in 2026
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

#ifndef NEST_INTERACT_CONNECTION_H
#define NEST_INTERACT_CONNECTION_H

// C++ includes:

// Includes from nest_interact:
#include <nest_interact/connector.h>

namespace nest_interact {
  /*
   * The Connection class carries the extra information needed for
   * setting up connectors and subconnectors during spatial and
   * temporal negotiation.  Connection objects are deallocated at the
   * end of the Runtime constructor.
   */
  class Connection {
  protected:
    Connector* connector_;
    int maxBuffered_;
  public:

    Connection (Connector* connector, int maxBuffered)
      : connector_ (connector),
	maxBuffered_ (maxBuffered) { }
    virtual ~Connection () { } // needed to make base polymorphic (!)
    Connector* connector () const { return connector_; }
    //void setConnector (Connector* connector) { connector_ = connector; }
    int maxBuffered () { return maxBuffered_; }
  };
  
  class OutputConnection : public Connection {
  private:
    int elementSize_;
  public:
    OutputConnection (Connector* connector,
		      int maxBuffered,
		      int elementSize);
    int elementSize () { return elementSize_; }
  };
  
  class InputConnection : public Connection {
  private:
    ClockState accLatency_;
    bool interpolate_;
  public:
    InputConnection (Connector* connector,
		     int maxBuffered,
		     ClockState accLatency,
		     bool interpolate);
    ClockState accLatency () { return accLatency_; }
    bool interpolate () { return interpolate_; }
  };

} // namespace nest_interact

#endif /* NEST_INTERACT_CONNECTION_H */
