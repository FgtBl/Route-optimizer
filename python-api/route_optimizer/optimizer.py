from route_optimizer_cpp import (
    Optimizer as NativeOptimizer,
    Client
)

from .models import Route


class Optimizer:

    def __init__(self):
        self.native = NativeOptimizer()

    def solve(
        self,
        clients,
        vehicle_capacity=1000.0
    ):
        native_clients = []

        for c in clients:

            client = Client()

            client.lat = c.lat
            client.lon = c.lon

            client.demand = c.demand

            client.ready_time = c.ready_time
            client.due_time = c.due_time

            native_clients.append(client)

        result = self.native.solve(
            native_clients,
            vehicle_capacity
        )

        return Route(
            route=result.route,
            distance=result.distance
        )