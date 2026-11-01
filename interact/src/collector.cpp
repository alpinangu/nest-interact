/*
 *  This file is part of NEST Interact.
 *  Copyright (C) 2009, 2022 INCF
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

#include <nest_interact/collector.h>
#include <nest_interact/debug.h>
#include "nest_interact/event.h"
#include "nest_interact/mpi_utils.h"

#include <algorithm>
#include <cstring>


namespace nest_interact {

  Collector::Interval::Interval (IndexInterval& interval)
  {
    setBegin (interval.begin ());
    setLength (interval.end () - interval.begin ());
  }
  

  void
  Collector::configure (DataMap* dmap, int maxsize)
  {
    dataMap = dmap;
    maxsize_ = maxsize;
  }
  

  IntervalTree<int, nest_interact::Interval, int>*
  Collector::buildTree ()
  {
    IntervalTree<int, nest_interact::Interval, int>* tree
      = new IntervalTree<int, nest_interact::Interval, int> ();
    
    IndexMap* indices = dataMap->indexMap ();
    for (IndexMap::iterator i = indices->begin ();
	 i != indices->end ();
	 ++i)
      {
	MUSIC_LOGR ("adding (" << i->begin () << ", " << i->end ()
		    << ", " << i->local () << ") to tree");
	tree->add (*i, i->local ());
      }

    tree->build ();
    
    return tree;
  }
  

  void
  Collector::addRoutingInterval (IndexInterval interval, BIFO* buffer)
  {
    BufferMap::iterator b = buffers.find (buffer);
    if (b == buffers.end ())
      {
	buffers.insert (std::make_pair (buffer, Intervals ()));
	b = buffers.find (buffer);
      }
    Intervals& intervals = b->second;
    intervals.push_back (Interval (interval));
  }


  void
  Collector::IntervalCalculator::operator() (int& offset)
  {
    interval_.setBegin (elementSize_
			* (interval_.begin () - offset));
    interval_.setLength (elementSize_ * interval_.length ());
  }


  void
  Collector::initialize ()
  {
    IntervalTree<int, nest_interact::Interval, int>* tree = buildTree ();
    
    for (BufferMap::iterator b = buffers.begin (); b != buffers.end (); ++b)
      {
	BIFO* buffer = b->first;
	Intervals& intervals = b->second;
	sort (intervals.begin (), intervals.end ());
	int elementSize = mpi_get_type_size (dataMap->type ());
	int size = 0;
	for (Intervals::iterator i = intervals.begin ();
	     i != intervals.end ();
	     ++i)
	  {
	    IntervalCalculator calculator (*i, elementSize);
	    MUSIC_LOGX ("searching for " << i->begin ());
	    tree->search (i->begin (), &calculator);
	    size += i->length ();
	  }
	buffer->configure (size, maxsize_);
      }
  }


  void
  Collector::collect (ContDataT* base)
  {
	ContDataT* dest = static_cast<ContDataT*> (base);
    for (BufferMap::iterator b = buffers.begin (); b != buffers.end (); ++b)
      {
	BIFO* buffer = b->first;
	Intervals& intervals = b->second;
	ContDataT* src = static_cast<ContDataT*> (buffer->next ());
	if (src == NULL)
	  // Out of data (remote has flushed)
	  return;
	for (Intervals::iterator i = intervals.begin ();
	     i != intervals.end ();
	     ++i)
	  {
	    MUSIC_LOGX ("collect to dest = " << static_cast<void*> (dest)
		       << ", begin = " << i->begin ()
		       << ", length = " << i->length ());

	    memcpy (dest + i->begin (), src, i->length ());
	    src += i->length ();
	  }
      }
  }

  void
  Collector::collect ()
  {
    collect (static_cast<ContDataT*> (dataMap->base ()));
  }

} // namespace nest_interact

