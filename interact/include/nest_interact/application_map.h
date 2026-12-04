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

/**
 * @file application_map.h
 * @brief Layout of all applications taking part in a NEST Interact run.
 *
 * A NEST Interact run is a single MPI job (MPI_COMM_WORLD) shared by several
 * independent programs, e.g. an agent in NEST, an encoder, a decoder and an 
 * environment. Each program is an "application" that occupies a
 * contiguous block of MPI ranks. Applications are ordered as in the
 * `applications` section of the YAML configuration. That order gives each
 * application its color and fixes the rank layout.
 *
 * Before replacing each process with its application binary, the Python
 * launcher (interact.launch) serializes the application map into the
 * `_INTERACT_CONFIG_` environment variable. At start-up, Configuration parses
 * this string and rebuilds an identical ApplicationMap on every rank. The map
 * is used to map ranks to applications, to determine application leaders and
 * to check that the MPI job has the expected size.
 */

#ifndef APPLICATION_MAP_H
#define APPLICATION_MAP_H

#include <sstream>
#include <vector>
#include <map>

namespace nest_interact
{

  /**
   * @brief Description of a single application.
   *
   * Holds the application's name, its number of MPI processes, its color
   * (position in the configuration), the world rank of its leader, and an
   * optional dictionary of application-specific configuration variables.
   */
  class ApplicationInfo
  {
    std::string name_;  ///< Application name as given in the configuration (e.g. "nest").
    int nProc_;         ///< Number of MPI processes assigned to the application.
    int color_;         ///< Index of the application in the configuration; equals its position in ApplicationMap when the map is built by ApplicationMap::read().
    int leader_;        ///< MPI_COMM_WORLD rank of the application's leader, or -1 if not yet resolved.
    std::map<std::string, std::string> app_dict_;   ///< Application-specific configuration variables (key -> value).
 
  public:

    /**
     * @brief Creates an application entry with an unresolved leader.
     *
     * @param name      Application name.
     * @param n         Number of MPI processes of the application.
     * @param c         Color (configuration index) of the application.
     * @param app_dict  Application-specific configuration variables.
     *
     * The leader is initialized to -1 and set later with set_leader().
     */
    ApplicationInfo (std::string name, int n, int c, std::map<std::string, std::string> app_dict) :
        name_ (name), nProc_ (n), color_ (c), leader_(-1), app_dict_(app_dict)
    {
    }

    /**
     * @brief Writes the application dictionary to a stream.
     *
     * Each entry is written as `:key=value`.
     *
     * @param out Output stream.
     */
    void write_app_dict(std::ostream& out);

    std::string
    name() const
    {
      return name_;
    }


    int
    color() const
    {
      return color_;
    }

    int
    leader() const
    {
      return leader_;
    }

    int
    nProc() const
    {
      return nProc_;
    }

    /**
     * @brief Sets the application leader.
     * @param leader_rank MPI_COMM_WORLD rank of the application's leader.
     */
    void
    set_leader(int leader_rank)
    {
      leader_ = leader_rank;
    }

    /**
     * @brief Looks up a variable in this application's dictionary.
     *
     * Only the application's own dictionary is searched. Use
     * ApplicationMap::get_variable() to fall back to the global dictionary.
     *
     * @param key Variable name.
     * @return Pointer to the stored value, or nullptr if @p key is not present.
     */
    const std::string*
    get_value(std::string const& key) const 
    {
        auto it = app_dict_.find(key);
        if (it == app_dict_.end())
            return nullptr;

        return &it->second;
    }

    /**
     * @brief Adds or overwrites a variable in the application dictionary.
     * @param var_name  Variable name.
     * @param var_value Variable value.
     */
    void
    set_app_dict(std::string var_name, std::string var_value)
    {
      app_dict_[var_name] = var_value;
    }

  };


  /**
   * @brief Table of all applications in a NEST Interact run.
   *
   * Stores one ApplicationInfo per application, in configuration order,
   * plus a dictionary of global configuration variables shared by all
   * applications.
   *
   * Applications occupy consecutive blocks of MPI_COMM_WORLD ranks in map
   * order: the first application owns ranks [0, nProc_0), the second owns
   * [nProc_0, nProc_0 + nProc_1), and so on. The lowest rank of each block
   * is that application's leader.
   *
   * Every process holds its own copy of the map, rebuilt with read() from
   * the `_INTERACT_CONFIG_` environment variable. It is normally accessed
   * through Configuration::applications() or Setup::applicationMap().
   */
  class ApplicationMap
  {
    std::vector<ApplicationInfo> apps_;               ///< Applications in configuration order.
    std::map<std::string, std::string> globaldict_;   ///< Global configuration variables shared by all applications.

  public:
    /** @brief Creates an empty application map. */
    ApplicationMap ();

    /**
     * @brief Finds an application by color.
     * @param color Application color.
     * @return Pointer to the matching entry, or nullptr if none exists.
     * @todo Return a reference instead of a pointer.
     */
    ApplicationInfo* lookup (int color);

    /**
     * @brief Finds an application by name.
     * @param name Application name.
     * @return Pointer to the matching entry, or nullptr if none exists.
     */
    ApplicationInfo* lookup(std::string name);

    /**
     * @brief Appends an application to the map.
     *
     * @param name      Application name.
     * @param n         Number of MPI processes.
     * @param c         Application color. By convention its position in the
     *                  map (size() before the call), as assigned by read().
     * @param localdict Application-specific configuration variables.
     *
     * @warning Invalidates pointers returned by lookup() and references
     *          returned by appAt() and operator[].
     */
    bool get_variable(int color, std::string const& key, std::string* result);

    /**
    * @brief Appends an application to the map.
    *
    * @param name      Application name.
    * @param n         Number of MPI processes.
    * @param c         Application color. By convention its position in the
    *                  map (size() before the call), as assigned by read().
    * @param localdict Application-specific configuration variables.
    *
    * @warning Invalidates pointers returned by lookup() and references
    *          returned by appAt() and operator[].
    */
    void add(std::string name, int n, int c, std::map<std::string, std::string> localdict);

    /**
     * @brief Adds or overwrites a global configuration variable.
     * @param var_name  Variable name.
     * @param var_value Variable value.
     */
    void add_global_dict(std::string var_name, std::string var_value);

    /**
     * @brief Adds or overwrites a variable in one application's dictionary.
     * @param app_name_ Name of the application.
     * @param var_name  Variable name.
     * @param var_value Variable value.
     * @pre An application named @p app_name_ exists in the map.
     */
    void add_local_dict (std::string app_name_, std::string var_name, std::string var_value);

    /**
     * @brief Writes one application's dictionary as `:key=value` pairs.
     * @param out Output stream.
     * @param i   Index of the application in the map.
     */
    void write_app_dict(std::ostream& out, int i);

    /**
     * @brief Writes the global dictionary as `:key=value` pairs.
     *
     * @param out Output stream.
     */
    void write_global_dict(std::ostream& out);

    /**
     * @brief Returns the application at index @p i.
     * @param i Index in the map, 0 <= i < size().
     */
    ApplicationInfo& appAt(int i);

    std::map<int, int> assignLeaders(std::string my_app_label);

    /**
     * @brief Fills the map from the APPLICATIONMAP field of `_INTERACT_CONFIG_`.
     *
     * Expects `SIZE:NAME0:NPROC0:...`, as produced by the Python launcher. 
     * Applications are appended in order and get colors 0, 1, 2, ... by position. 
     * Their dictionaries start empty and their leaders unresolved (-1).
     *
     * @param in Input stream positioned at SIZE. On return it is positioned immediately after the last NPROC.
     * @todo Populate the application dictionaries from the configuration string?? How to set the global and local dict apart and where do we set them?
     */
    void read (std::istringstream& in);

    int nProcesses();

    int size() const
    { return apps_.size(); }

    std::vector<ApplicationInfo>::iterator begin() 
    { return apps_.begin(); }

    std::vector<ApplicationInfo>::iterator end()
    { return apps_.end(); }

    ApplicationInfo& operator[](int idx) 
    { return apps_[idx]; }

  };

} //namespace nest_interact

#endif /* APPLICATION_MAP_H */
