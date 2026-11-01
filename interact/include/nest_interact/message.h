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

#ifndef MESSAGE_H
#define MESSAGE_H

// Includes from nest_interact:
#include <nest_interact/index_map.h>

namespace nest_interact {

  class MessageHeader {
  public:
    typedef struct {
      double t;
      int size;
    } header_t;

  private:
    union {
      header_t header;
      char data[sizeof (header_t)];
    } u;
    
  public:
    MessageHeader (double t, int size)
    {
      u.header.t = t;
      u.header.size = size;
    }

    double t () { return u.header.t; }
    double size () { return u.header.size; }
    void* data () { return u.data; }
  };

  class MessageHandler {
  public:
    virtual void operator () (double t, void* msg, size_t size) = 0;
    virtual ~MessageHandler() {}
  };
  
  class MessageHandlerDummy : public MessageHandler {
  public:
    virtual void operator () (double t, void* msg, size_t size) { };
  };
  
  class MessageHandlerProxy
    : public MessageHandler {
    void (*messageHandler) (double t, void* msg, size_t size);
  public:
    MessageHandlerProxy () { }
    MessageHandlerProxy (void (*mh) (double t, void* msg, size_t size))
      : messageHandler (mh) { }
    void operator () (double t, void* msg, size_t size)
    {
      messageHandler (t, msg, size);
    }
  };

} //namespace nest_interact

#endif /* MESSAGE_H */
