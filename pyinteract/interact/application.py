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
