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

#ifndef INDEX_MAP_FACTORY_H
#define INDEX_MAP_FACTORY_H

// C++ includes:
#include <vector>

// Includes from nest_interact:
#include <nest_interact/index_map.h>

namespace nest_interact {

  class IndexMapFactory : public IndexMap {
    std::vector<IndexInterval> indices_;
  public:
    class iterator : public IndexMap::IteratorImplementation {
      const IndexInterval* intervalPtr;
    public:
      iterator (const IndexInterval* ptr) : intervalPtr (ptr) { }
      virtual const IndexInterval operator* () { return *intervalPtr; }
      virtual const IndexInterval* dereference () { return intervalPtr; }
      virtual bool isEqual (IteratorImplementation* i) const
      {
	return intervalPtr == static_cast<iterator*> (i)->intervalPtr;
      }
      virtual void operator++ () { ++intervalPtr; }
      virtual IteratorImplementation* copy ()
      {
	return new iterator (intervalPtr);
      }
    };
    
    IndexMapFactory ();
    IndexMapFactory (std::vector<IndexInterval>& indices);
    void add (int begin, int end, int local);
    void build ();
    virtual IndexMap::iterator begin ();
    virtual const IndexMap::iterator end () const;
    virtual IndexMap* copy ();    
  };

} // namespace nest_interact

#endif /* INDEX_MAP_FACTORY_H */
