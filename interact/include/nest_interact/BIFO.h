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

#ifndef BIFO_H
#define BIFO_H

// C++ includes:
#include <vector>

// Includes from nest_interact:
#include <nest_interact/FIBO.h>

namespace nest_interact {

  class BIFO {
  private:
    std::vector<char> buffer;
    int elementSize_;
    int size;			// size of buffer

    // These two variables are used to insert data:
    
    int beginning;		// beginning of last block
    int end;			// end of last block

    // These two variables are used to read data:
    
    int current;
    int top;			// upper bound of valid data

    void grow (int newSize);
    
    int maxBlockSize_;
  public:
    BIFO () { }
    void configure (int elementSize, int maxBlockSize);

    // Duplicate the single element in the buffer to a total of nElements
    // 0 is allowed as argument in which case the buffer is emptied
    void fill (int nElements);
    
    bool isEmpty ();
    // NOTE: find better return type
    void* insertBlock ();
    // size in bytes
    void trimBlock (int size);
    void* next ();
  };
  
  
} // namespace nest_interact

#endif /* BIFO_H */
