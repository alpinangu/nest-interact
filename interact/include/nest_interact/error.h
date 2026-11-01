/*
 *  This file is part of NEST Interact.
 *  Copyright (C) 2007, 2009 INCF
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

#ifndef ERROR_H
#define ERROR_H


#include <sstream>
#include <string>

namespace nest_interact {

  void error ();
  void hang ();
  void error (std::string msg);
  void error (std::ostringstream& ostr);
  void error0 (std::string msg);
  void errorRank (std::string msg);
  void checkOnce (bool& flag, std::string msg);
  void checkInstantiatedOnce (bool& flag, std::string className);
  void checkCalledOnce (bool& isCalled,
			std::string funcName,
			std::string suffix);
  
} // namespace nest_interact

#endif /* ERROR_H */
