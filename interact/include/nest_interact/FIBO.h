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