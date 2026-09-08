/*
 *  This file is part of MUSIC.
 *  Copyright (C) 2008, 2009 INCF
 *
 *  MUSIC is free software; you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published by
 *  the Free Software Foundation; either version 3 of the License, or
 *  (at your option) any later version.
 *
 *  MUSIC is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *  GNU General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License
 *  along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */
/* remedius
 * event_routingmap.hh and event_routingmap.cc were added to the repository
 * as a new hierarchy for EventRoutingMap class.
 * Before EventRoutingMap class was defined in event_router.cc file.
 * EventRoutingMap class keeps the former methods however it became a template
 * due to different data types needed for processing events on the receiver and sender sides.
 */

#ifndef FIBO_H
#define FIBO_H

// C++ includes:
#include <vector>

namespace nest_interact {

  class FIBO {
  private:
    static const int nInitial_ = 10;
    
    std::vector<char> buffer_;
    int elementSize_;
    int size_;
    int current_;

    void grow (int newSize);
    
  public:
    FIBO () { }
    FIBO (int elementSize);
    void configure (int elementSize);
    bool isEmpty ();
    // NOTE: find better return type
    void* insert ();
    void insert (void* elements, int n_elements);
    void clear ();
    void nextBlockNoClear (void*& data, int& size);
    void nextBlock (void*& data, int& size);
    unsigned int size () { return size_; } //*fixme* should be n elements
  };
  
  
} // namespace nest_interact

#endif /* FIBO.H */