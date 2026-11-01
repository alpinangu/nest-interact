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

from dataclasses import dataclass, field
from enum import IntEnum

from .config import (
    CommunicationType,
    ProcessingMethod,
    InteractConfig,
)

from .application import ApplicationInfo, ApplicationMap

class PortDirection(IntEnum):
    # Matches the C++ ConnectivityInfo::PortDirection values.
    OUTPUT = 0
    INPUT = 1

@dataclass(frozen=True)
class ConnectorInfo:
    receiver_app: str
    receiver_port: str
    receiver_port_code: int

    remote_leader: int
    remote_np: int

    comm_type: CommunicationType
    proc_method: ProcessingMethod

@dataclass
class ConnectivityInfo:
    direction: PortDirection
    width: int | None
    connections: list[ConnectorInfo] = field(default_factory=list)

def _add_connection(
    connectivity: dict[str, ConnectivityInfo],
    *,
    local_port: str,
    direction: PortDirection,
    width: int | None,
    connector: ConnectorInfo,
) -> None:
    info = connectivity.get(local_port)

    if info is None:
        info = ConnectivityInfo(
            direction=direction,
            width=width,
        )
        connectivity[local_port] = info

    elif info.direction != direction:
        raise ValueError(
            f"port '{local_port}' cannot be used as both "
            f"an input and an output port"
        )

    elif info.width != width:
        raise ValueError(
            f"port '{local_port}' has inconsistent widths: "
            f"{info.width} and {width}"
        )

    info.connections.append(connector)

Connectivity = dict[str, ConnectivityInfo]

def _build_connectivity(
    config: InteractConfig,
    application_map: ApplicationMap,
    current_app: ApplicationInfo,
) -> Connectivity:
    applications_by_name = {
        app.name: app
        for app in application_map
    }

    connectivity: Connectivity = {}

    receiver_port_codes: dict[str, int] = {}

    for connection in config.connections:
        sender_app_name, sender_port = connection.sender.split(".", 1)
        receiver_app_name, receiver_port = connection.receiver.split(".", 1)

        # IMPORTANT:
        # Assign the receiver-port code for every connection,
        # even if the current application is not involved.
        if connection.receiver not in receiver_port_codes:
            receiver_port_codes[connection.receiver] = len(
                receiver_port_codes
            )

        port_code = receiver_port_codes[connection.receiver]

        sender_app = applications_by_name[sender_app_name]
        receiver_app = applications_by_name[receiver_app_name]

        if current_app.name == sender_app_name:
            _add_connection(
                connectivity,
                local_port=sender_port,
                direction=PortDirection.OUTPUT,
                width=connection.width,
                connector=ConnectorInfo(
                    receiver_app=receiver_app_name,
                    receiver_port=receiver_port,
                    receiver_port_code=port_code,
                    remote_leader=receiver_app.leader,
                    remote_np=receiver_app.np,
                    comm_type=connection.comm_type,
                    proc_method=connection.proc_method,
                ),
            )

        elif current_app.name == receiver_app_name:
            _add_connection(
                connectivity,
                local_port=receiver_port,
                direction=PortDirection.INPUT,
                width=connection.width,
                connector=ConnectorInfo(
                    receiver_app=receiver_app_name,
                    receiver_port=receiver_port,
                    receiver_port_code=port_code,
                    remote_leader=sender_app.leader,
                    remote_np=sender_app.np,
                    comm_type=connection.comm_type,
                    proc_method=connection.proc_method,
                ),
            )

    return connectivity

def _serialize_connectivity(
    connectivity: Connectivity,
) -> str:
    parts = [str(len(connectivity))]

    for local_port in sorted(connectivity):
        info = connectivity[local_port]

        width = -1 if info.width is None else info.width

        parts.extend([
            local_port,
            str(int(info.direction)),
            str(width),
            str(len(info.connections)),
        ])

        for connection in info.connections:
            parts.extend([
                connection.receiver_app,
                connection.receiver_port,
                str(connection.receiver_port_code),
                str(connection.remote_leader),
                str(connection.remote_np),

                str(int(connection.comm_type == CommunicationType.POINT_TO_POINT)),
                str(int(connection.proc_method == ProcessingMethod.TABLE)),
            ])

    return ":".join(parts)