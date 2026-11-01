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

#include <nest_interact/connection.h>

namespace nest_interact {

  OutputConnection::OutputConnection (Connector* connector,
				      int maxBuffered,
				      int elementSize)
    : Connection (connector, maxBuffered),
      elementSize_ (elementSize)
  {

  }

  InputConnection::InputConnection (Connector* connector,
				    int maxBuffered,
				    ClockState accLatency,
				    bool interpolate)
    : Connection (connector, maxBuffered),
      accLatency_ (accLatency),
      interpolate_ (interpolate)

  {
  }

} // namespace nest_interact