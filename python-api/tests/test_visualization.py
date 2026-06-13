from pathlib import Path

from route_optimizer import RouteVisualizer
from conftest import create_clients


def test_create_map():

    visualizer = RouteVisualizer()

    clients = create_clients()

    route = [0, 1, 2, 3, 4]

    file = visualizer.create_map(
        clients,
        route,
        "test_map.html"
    )

    assert Path(file).exists()


def test_create_plot():

    visualizer = RouteVisualizer()

    clients = create_clients()

    route = [0, 1, 2, 3, 4]

    visualizer.create_plot(
        clients,
        route
    )

    assert True