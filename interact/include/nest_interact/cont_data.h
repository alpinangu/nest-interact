/*
 *  This file is part of NEST Interact.
 *  Copyright (C) 2007, 2008 INCF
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

#ifndef CONT_DATA_H
#define CONT_DATA_H

// C++ includes:

// Includes from nest_interact:
#include <nest_interact/data_map.h>

namespace nest_interact {

  class ContData : public DataMap {
  public:
    ContData (IndexMap* map);
    ContData (int baseIndex, int size);
  };

} // namespace nest_interact

#endif /* COMMUNICATION_H */