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

#ifndef COLLECTOR_H
#define COLLECTOR_H

// C++ includes:
#include <map>
#include <vector>

// Includes from nest_interact:
#include <nest_interact/data_map.h>
#include <nest_interact/BIFO.h>
#include <nest_interact/interval_tree.h>

namespace nest_interact {

  /**
   * The Collector is responsible for collecting data from a set of
   * input buffers in BufferMap and store them in the state variables
   * represented by a DataMap.
   */
  class Collector {
  public: //for BG compiler
    class Interval : public nest_interact::Interval {
    public:
      Interval (IndexInterval& interval);
      bool operator< (const Interval& ref) const
      { return begin () < ref.begin (); }
      // length field is stored overlapping the end field so that the
      // interval information can be "recompiled" for space and time
      // efficiency
      int length () const { return end (); }
      void setLength (int length) { setEnd (length); }
    };
private:
    class IntervalCalculator : public IntervalTree<int, nest_interact::Interval, int>::Action {
      Interval& interval_;
      int elementSize_;
    public:
      IntervalCalculator (Interval& interval, int elementSize)
	: interval_ (interval), elementSize_ (elementSize) { };
      void operator() (int& offset);
    };
    
    typedef std::vector<Interval> Intervals;
    typedef std::map<BIFO*, Intervals> BufferMap;

    DataMap* dataMap;
    int maxsize_;
    BufferMap buffers;

    IntervalTree<int, nest_interact::Interval, int>* buildTree ();
  public:
    // caller manages deallocation but guarantees existence
    /* remedius
     * second argument int allowedBuffered was changed to int maxsize
     */
    void configure (DataMap* dmap, int maxsize);
    void initialize ();
    void addRoutingInterval (IndexInterval i, BIFO* b);
    void collect ();
    void collect (ContDataT* base);
  };
    
} // namespace nest_interact

#endif /* COLLECTOR_H */