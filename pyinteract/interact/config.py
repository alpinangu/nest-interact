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

from enum import Enum
from pathlib import Path
from typing import Annotated, Self

from pydantic import (
    BaseModel,
    ConfigDict,
    Field,
    StringConstraints,
    field_validator,
    model_validator,
)

NonEmptyStr = Annotated[
    str,
    StringConstraints(strip_whitespace=True, min_length=1),
]

PositiveInt = Annotated[int, Field(gt=0)]

ConfigValue = str | int | float | bool


class CommunicationType(str, Enum):
    POINT_TO_POINT = "point-to-point"
    COLLECTIVE = "collective"


class ProcessingMethod(str, Enum):
    TREE = "tree"
    TABLE = "table"


class ApplicationConfig(BaseModel):
    model_config = ConfigDict(extra="forbid")

    binary: NonEmptyStr
    np: PositiveInt

    argv: list[str] = Field(default_factory=list)
    working_dir: Path | None = None

    variables: dict[NonEmptyStr, ConfigValue] = Field(
        default_factory=dict
    )


class ConnectionConfig(BaseModel):
    model_config = ConfigDict(extra="forbid")

    sender: NonEmptyStr
    receiver: NonEmptyStr

    width: PositiveInt | None = None

    comm_type: CommunicationType = CommunicationType.POINT_TO_POINT
    proc_method: ProcessingMethod = ProcessingMethod.TREE

    @field_validator("sender", "receiver")
    @classmethod
    def validate_port(cls, value: str) -> str:
        app, separator, port = value.partition(".")

        if not separator or not app or not port:
            raise ValueError(
                "port field must have the form '<application>.<port>'"
            )

        return value

    @model_validator(mode="after")
    def validate_different_applications(self) -> Self:
        sender_app = self.sender.partition(".")[0]
        receiver_app = self.receiver.partition(".")[0]

        if sender_app == receiver_app:
            raise ValueError(
                "an application cannot connect to itself"
            )

        return self


class InteractConfig(BaseModel):
    model_config = ConfigDict(extra="forbid")

    applications: dict[NonEmptyStr, ApplicationConfig] = Field(
        min_length=2
    )

    connections: list[ConnectionConfig] = Field(
        min_length=1
    )

    global_variables: dict[NonEmptyStr, ConfigValue] = Field(
        default_factory=dict
    )

    @model_validator(mode="after")
    def validate_connection_applications(self) -> Self:
        for connection in self.connections:
            sender_app = connection.sender.partition(".")[0]
            receiver_app = connection.receiver.partition(".")[0]

            if sender_app not in self.applications:
                raise ValueError(
                    f"connection references unknown sender application "
                    f"'{sender_app}'"
                )

            if receiver_app not in self.applications:
                raise ValueError(
                    f"connection references unknown receiver application "
                    f"'{receiver_app}'"
                )

        return self