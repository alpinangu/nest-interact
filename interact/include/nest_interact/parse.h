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

#ifndef PARSE_H
#define PARSE_H

// C++ includes:
#include <string>
#include <vector>
#include <istream>

namespace nest_interact {
  
  class Parser {
    //a: private by default
    std::istream* in;
    void parseString (std::ostringstream& arg, char delim);
  public:
    Parser (std::string s);
    ~Parser();
    bool eof () { return in->eof (); }
    void ignoreWhitespace ();
    std::string nextArg ();
  };

  //a: not a part of the Parser class because we call it without creating an instance
  char ** parseArgs (std::string cmd,
		     std::string args,
		     int* argc);
} // namespace nest_interact

#endif /* PARSE_H */
