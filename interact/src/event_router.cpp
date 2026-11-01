/*
 *  This file is part of NEST Interact.
 *  Copyright (C) 2008, 2009, 2022 INCF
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

#include <nest_interact/event.h>
#include <nest_interact/event_router.h>

#include <algorithm>
#include <cassert>
#include <cstring>

namespace nest_interact {

  OutputRoutingData::OutputRoutingData (const IndexInterval &i, FIBO* b) : EventRoutingData(i), buffer_ (b)
  {
  }

  void
  OutputRoutingData::process (double t, int id)
  {
    Event* e = static_cast<Event*> (buffer_->insert ());
    e->t = t;
    e->id = id;
  }

  void
  DirectRouter::processExtra (double t, int id)
  {
    unsigned int pos = extra_.size ();
    extra_.resize (pos + sizeof (Event));
    Event* e = static_cast<Event*> (static_cast<void*> (&extra_[pos]));
    e->t = t;
    e->id = id;
  }

  void
  DirectRouter::setOutputBuffer (void* buffer, unsigned int size)
  {
    if (size == size_)
      {
	// Buffer relocated
	buffer_ = static_cast<char*> (buffer);
	return;
      }
    assert (size - size_ == extra_.size ());
    buffer_ = static_cast<char*> (buffer);
    memcpy (buffer_ + size_, &extra_[0], extra_.size ());
    extra_.clear ();
    std::vector<char> (extra_).swap (extra_); // trim
    size_ = size;
  }

} // namespace nest_interact
