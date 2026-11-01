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

#ifndef DATA_MAP_H
#define DATA_MAP_H

// C++ includes:
#include <mpi.h>

// Includes from nest_interact:
#include <nest_interact/index_map.h>

namespace nest_interact {

  typedef char ContDataT;

  /*
   * The current interface should maybe be changed so that data maps
   * are read as a set of pairs of intervals and addresses similar to
   * the EventRoutingData data structure.  This allows for easier
   * extension to more generic types of data maps.
   */

  class DataMap {
  protected:
    void* base_;
  public:
    DataMap () { };
    virtual ~DataMap () { };
    DataMap (void* base) : base_ (base) { };
    virtual DataMap* copy () = 0;
    void* base () const { return base_; }
    virtual MPI_Datatype type () = 0;
    virtual IndexMap* indexMap () = 0;
  };

} // namespace nest_interact

#endif /* DATA_MAP_H */