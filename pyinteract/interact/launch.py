#  This file is part of NEST Interact.
#  Copyright (C) 2026 The NEST Initiative
# 
#  NEST Interact is free software: you can redistribute it and/or modify it under
#  the terms of the GNU General Public License as published by the Free
#  Software Foundation, either version 3 of the License, or (at your option)
#  any later version.
#
#  NEST Interact is distributed in the hope that it will be useful, but WITHOUT ANY
#  WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS
#  FOR A PARTICULAR PURPOSE. See the GNU General Public License for more details.
#
#  You should have received a copy of the GNU General Public License along
#  with NEST Interact. If not, see <https://www.gnu.org/licenses/>.

import os
from typing import NoReturn

from .pyinteract import predictRank

from .config import ConfigValue, InteractConfig

from .application import (
    ApplicationInfo,
    ApplicationMap,
    _build_application_map,
    _application_for_rank,
    _serialize_application_map,
)

from .connectivity import (
    Connectivity,
    _build_connectivity,
    _serialize_connectivity,
)

def _get_rank() -> int:
    rank = predictRank()

    if rank < 0:
        raise RuntimeError("Could not determine MPI rank")

    return rank

def _serialize_config_value(value: ConfigValue) -> str:
    if isinstance(value, bool):
        return "true" if value else "false"

    return str(value)

def _serialize_variables(
    variables: dict[str, ConfigValue],
) -> str:
    return "".join(
        f":{name}={_serialize_config_value(value)}"
        for name, value in sorted(variables.items())
    )

def _build_environment(
    config: InteractConfig,
    application_map: ApplicationMap,
    current_app: ApplicationInfo,
    connectivity: Connectivity,
) -> str:
    local_variables = dict(current_app.config.variables)

    # Preserve the original C++ configuration keys.
    local_variables["binary"] = current_app.config.binary

    if current_app.config.argv:
        local_variables["argv"] = " ".join(current_app.config.argv)

    if current_app.config.working_dir is not None:
        local_variables["wd"] = str(current_app.config.working_dir)

    return (
        f"{current_app.name}:{current_app.color}:"
        f"{_serialize_application_map(application_map)}:"
        f"{_serialize_connectivity(connectivity)}"
        f"{_serialize_variables(local_variables)}"
        f"{_serialize_variables(config.global_variables)}"
    )

def _prepare_launch(config: InteractConfig):
    application_map = _build_application_map(config)

    rank = _get_rank()

    current_app = _application_for_rank(
        rank,
        application_map,
    )

    connectivity = _build_connectivity(
        config,
        application_map,
        current_app,
    )

    return application_map, current_app, connectivity

def launch(config: InteractConfig) -> NoReturn:
    application_map, current_app, connectivity = _prepare_launch(config)

    env = _build_environment(
        config,
        application_map,
        current_app,
        connectivity,
    )

    os.environ["_INTERACT_CONFIG_"] = env

    if current_app.config.working_dir is not None:
        os.chdir(current_app.config.working_dir)

    binary = current_app.config.binary
    argv = [binary, *current_app.config.argv]

    os.execvp(binary, argv)