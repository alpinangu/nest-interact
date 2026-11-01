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

#ifndef CONFIGURATION_H
#define CONFIGURATION_H

// C++ includes:
#include <string>
#include <map>

// Includes from nest_interact:
#include <nest_interact/application_map.h>
#include <nest_interact/connectivity.h>

namespace nest_interact 
{

  class Configuration {
  public:
      //a: Stores name of the environment variable that stores the config file adress
      //a: It hols: app_name_:colour_(probably rank, but we dont use it during setup):total_number_of_apps:application_map(w/o the coulour)
      //a: application map is the name of the app and its number of process, colour is their order in the env var
      static const char* const configEnvVarName;
      typedef std::map<std::string, std::string> ConfigDict;
  private:

    //a: holds this processes application name, during launch we put its name on the env var first
    std::string app_name_;

    ApplicationMap* applications_;
    Connectivity* connectivityMap_;

    //a: contains the information of non app section key-value pairs
    Configuration* defaultConfig_;

    //a: Here we store the key-value pairs from the parsed sections.
    std::map<std::string, std::string> dict_;


  public:

    Configuration ();
    Configuration (std::string configStr);

    ~Configuration ();

    void writeEnv ();

    bool lookup (std::string name);

    bool lookup (std::string name, int* result);

    bool lookup (std::string name, double* result);

    bool lookup(std::string name, std::string* result);

    bool lookup (std::string name, bool* result);

    void insert (std::string name, std::string value);

    const ConfigDict &getDict();

    void setDict(const ConfigDict &dict);

    void resetDict();

    std::string Name();

    void setName( std::string name);

    int Color ();

    int Leader ();

    ApplicationMap* applications ();

    Connectivity* connectivityMap ();

    Configuration* defaultConfig();

  private:

    void init ();

    void parse (std::string configStr);

    void write (std::ostringstream& env, Configuration* mask);

  };

} // namespace nest_interact

#endif /* COMMUNICATION_H */
