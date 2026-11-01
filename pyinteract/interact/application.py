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

from dataclasses import dataclass

from .config import ApplicationConfig, InteractConfig

@dataclass(frozen=True)
class ApplicationInfo:
    name: str
    color: int
    leader: int
    config: ApplicationConfig

    @property
    def np(self) -> int:
        return self.config.np

ApplicationMap = list[ApplicationInfo]   

def _build_application_map(
    config: InteractConfig,
) -> ApplicationMap:

    application_map: ApplicationMap = []
    leader = 0

    for color, (name, app) in enumerate(config.applications.items()):
        application_map.append(
            ApplicationInfo(
                name=name,
                color=color,
                leader=leader,
                config=app,
            )
        )

        leader += app.np

    return application_map

def _serialize_application_map(
    application_map: ApplicationMap,
) -> str:
    parts = [str(len(application_map))]

    for app in application_map:
        parts.extend([
            app.name,
            str(app.np),
        ])

    return ":".join(parts)

def _application_for_rank(
    rank: int,
    application_map: ApplicationMap,
) -> ApplicationInfo:
    for app in application_map:
        if app.leader <= rank < app.leader + app.np:
            return app

    raise RuntimeError(
        f"MPI rank {rank} does not belong to any configured application"
    )
