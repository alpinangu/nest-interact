/*
 *  This file is part of NEST Interact.
 *  Copyright (C) 2007, 2008, 2009 INCF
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

#ifndef INTERVAL_H
#define INTERVAL_H

// C++ includes:
#include <ostream>

namespace nest_interact {

  class Interval {
    int begin_;
    int end_;
  public:
    Interval () { }
    Interval (int b, int e) : begin_ (b), end_ (e) { }
    ~Interval () { }
    int begin () const { return begin_; }
    int end () const { return end_; }
    void setBegin (int begin) { begin_ = begin; }
    void setEnd (int end) { end_ = end; }
    bool operator< (const Interval& data) const
    {
      return begin () < data.begin ();
    }

  };

  // support printed representation
  inline std::ostream&
  operator<< (std::ostream& os, const Interval& ival)
  {
    os << "[" << ival.begin () << ", " << ival.end () << ")";
    return os;
  }

} // namespace nest_interact

#endif /* INTERVAL.H */