import os
import sys

if os.name != "nt":
    sys.path.insert(
        0,
        "/app/docker-build/python-api"
    )
print("cwd =", os.getcwd())
sys.path.insert(
    0,
    r"C:\CourseWork\out\build\x64-Debug\python-api"
)

sys.path.insert(
    0,
    r"C:\CourseWork\python-api"
)

import route_optimizer_cpp

print("Loaded:")
print(route_optimizer_cpp.__file__)

from route_optimizer import (
    Optimizer,
    RouteVisualizer
)

from route_optimizer_cpp import Client


def build_clients():

    clients = []

    data = [
        (10, 10, 100, 0, 1000),
        (20, 15, 250, 0, 1000),
        (30, 50, 300, 500, 1000),
        (60, 40, 400, 0, 1),
        (80, 20, 500, 0, 1000)
    ]

    for lat, lon, demand, ready, due in data:

        client = Client()

        client.lat = lat
        client.lon = lon

        client.demand = demand

        client.readyTime = ready
        client.dueTime = due

        clients.append(client)

    return clients

def main():

    clients = build_clients()

    optimizer = Optimizer()

    vehicle_capacity = 1000

    print("Running optimization...")

    result = optimizer.native.solve(
        clients,
        vehicle_capacity
    )

    print("\n=== RESULT ===")

    print(
        f"Fitness: {result.distance}"
    )

    print(
        f"Route: {result.route}"
    )

    print("\n=== CLIENTS ===")

    total_demand = 0

    for i, client in enumerate(clients):

        total_demand += client.demand

        print(
            f"{i}: "
            f"({client.lat}, {client.lon}) "
            f"demand={client.demand} "
            f"window=[{client.readyTime}, {client.dueTime}]"
        )

    print(
        f"\nTotal demand = {total_demand}"
    )

    visualizer = RouteVisualizer()

    html_file = visualizer.create_map(
        clients,
        result.route,
        "optimized_route.html"
    )

    print(
        f"\nMap saved: {html_file}"
    )

    visualizer.create_plot(
        clients,
        result.route
    )


if __name__ == "__main__":
    main()