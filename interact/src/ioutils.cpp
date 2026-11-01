/*
 *  This file is part of NEST Interact.
 *  Copyright (C) 2008, 2009 INCF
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

#include <cstdio>

#include <interact-common/ioutils.h>

namespace nest_interact 
{

namespace IOUtils 
{

void
write (std::ostringstream& out, std::string s)
{
    std::istringstream value (s);
    while (true)
    {
        int c;
        switch (c = value.get ())
        {
            case '\\':
            case ':':
                out << '\\';
            default:
                out << (char) c;
                continue;
            case EOF:
                break;
        }
        break;
    }
}

std::string
read (std::istringstream& in, int delim)
{
    std::ostringstream value;
    while (true)
    {
        int c = in.peek ();
        switch (c)
        {
            case '\\':
                in.get ();
                value << (char) in.get ();
                continue;
            default:
                if (c == delim)
                break;
                value << (char) in.get ();
                continue;
            case EOF:
                break;
        }
        break;
    }
    return value.str ();
}

std::string
read (std::istringstream& in)
{
    return read (in, ':');
}

} // namespace IOUtils
  
} // namespace nest_interact
