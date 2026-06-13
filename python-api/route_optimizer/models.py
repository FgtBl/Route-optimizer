from dataclasses import dataclass


@dataclass
class Route:

    route: list[int]
    distance: float


@dataclass
class DeliveryPoint:

    latitude: float
    longitude: float

    demand: float = 0

    service_time: float = 0


@dataclass
class Client:

    lat: float
    lon: float

    demand: float = 0.0

    ready_time: float = 0.0

    due_time: float = 999999.0