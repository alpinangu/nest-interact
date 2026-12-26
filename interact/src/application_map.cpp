/*
 *  This file is part of NEST Interact.
 *  Copyright (C) 2008, 2009, 2022 INCF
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


// C++ includes:
#include <mpi.h>
#include <map>
#include <string>

//Includes from multi_network
#include <nest_interact/ioutils.h>
#include <nest_interact/application_map.h>

namespace nest_interact
{

void
ApplicationInfo::write_app_dict(std::ostream& out)
{
  for (auto pos = app_dict_.begin (); pos != app_dict_.end (); ++pos)
  {
    std::string name = pos->first;
    out << ':' << name << '=';
    auto val = &pos->second;
    std::string value = *val;
    out << value;
  }
}

ApplicationMap::ApplicationMap()
{
}

ApplicationInfo*
ApplicationMap::lookup (int color)
{
  for(auto i = apps_.begin (); i != apps_.end (); ++i)
    {
      if (i->color() == color)
        return &*i;
    }
  return 0;
}

ApplicationInfo*
ApplicationMap::lookup(std::string name)
{
  for(auto it = apps_.begin(); it != apps_.end(); it++)
  {
    if(it->name() == name)
      return &*it;
  }
  return nullptr;
}

bool
ApplicationMap::get_variable(int color, std::string const& key, std::string* result)
{
    ApplicationInfo* app_info = lookup(color);
    if (!app_info) 
        return false;   // No such app

    // Try the app‐specific dictionary
    if (auto opt = app_info->get_value(key)) 
    {
        // must be a string
          *result = *opt;
          return true;
    }

    // Fallback to global map
    auto it = globaldict_.find(key);
    if (it == globaldict_.end())
        return false;   // No such key anywhere

    if (auto pstr = &it->second) 
    {
        *result = *pstr;
        return true;
    }
}


void
ApplicationMap::add (std::string name, int n, int c, std::map<std::string, std::string> localdict)
{
  apps_.push_back (ApplicationInfo (name, n, c, localdict));
}

void 
ApplicationMap::add_global_dict (std::string var_name, std::string var_value)
{
  globaldict_[var_name] = var_value;
}

void 
ApplicationMap::add_local_dict (std::string app_name_, std::string var_name, std::string var_value)
{
  lookup(app_name_)->set_app_dict(var_name, var_value);
}

void
ApplicationMap::write_app_dict(std::ostream& out, int i)
{
  apps_[i].write_app_dict(out);
}

void
ApplicationMap::write_global_dict(std::ostream& out)
{
  for (auto pos = globaldict_.begin (); pos != globaldict_.end (); ++pos)
  {
    std::string name = pos->first;
    out << ':' << name << '=';
    auto val = &pos->second;
    std::string value = *val;
    out << value;
  }
}

ApplicationInfo&
ApplicationMap::appAt (int i)
{
  return apps_[i];
}

void
ApplicationMap::read (std::istringstream& in)
{
  int nApp;
  in >> nApp;

  for (int i = 0; i < nApp; ++i)
    {
      in.ignore ();
      std::string name = IOUtils::read (in);
      in.ignore ();
      int np;
      in >> np;

      //TODO: need to add an updater function to populate this later.
      std::map<std::string, std::string> localdict;

      add (name, np, i, localdict);
    }

}

int ApplicationMap::nProcesses()
{
  int n = 0;
  for ( auto it = begin(); it != end(); ++it )
    n += it->nProc();
  return n;
}

  std::map<int, int>
  ApplicationMap::assignLeaders (std::string my_app_label)
  {
    std::map<int, int> leaders;

    int size;
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    int rank;
    MPI_Comm_rank (MPI_COMM_WORLD, &rank);

    int *colors = new int[size];
    colors[rank] = lookup (my_app_label)->color ();
    MPI_Allgather (MPI_IN_PLACE, 0, MPI_INT, colors, 1, MPI_INT, MPI_COMM_WORLD);

    int prev_color = -1;
    for (int i = 0; i < size; ++i)
      {
        if (colors[i] != prev_color)
          {
            ApplicationInfo* info = lookup (colors[i]);
            info->set_leader(i);
            leaders[info->color ()] = i;
            prev_color = colors[i];
          }
      }
    delete[] colors;
    return leaders;
  }


}
