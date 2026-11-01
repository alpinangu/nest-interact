/*
 *  This file is part of NEST Interact.
 *  Copyright (C) 2007, 2008, 2009, 2022 INCF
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


#ifndef ARRAY_DATA_H
#define ARRAY_DATA_H

// C++ includes:

// Includes from nest_interact:
#include <nest_interact/data_map.h>

namespace nest_interact {

  /*
   * This data map is part of the MUSIC API and documented
   * in section 4.3.9 of the MUSIC manual.
   */

  class ArrayData : public DataMap {
    MPI_Datatype type_;
    IndexMap* indexMap_;
  public:
    ArrayData (void* buffer, MPI_Datatype type, IndexMap* map);
    ArrayData (void* buffer, MPI_Datatype type, int baseIndex, int size);
    virtual ~ArrayData ();
    virtual DataMap* copy ();
    virtual MPI_Datatype type () { return type_; }
    virtual IndexMap* indexMap () { return indexMap_; }
  };

} // namespace nest_interact

#endif /* ARRAY_DATA_H */
