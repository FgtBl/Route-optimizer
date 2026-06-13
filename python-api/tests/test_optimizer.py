from route_optimizer import Optimizer
from conftest import create_clients


def test_optimizer_creation():

    optimizer = Optimizer()

    assert optimizer is not None


def test_solve_returns_result():

    optimizer = Optimizer()

    clients = create_clients()

    result = optimizer.native.solve(
        clients,
        1000
    )

    assert result is not None


def test_distance_positive():

    optimizer = Optimizer()

    clients = create_clients()

    result = optimizer.native.solve(
        clients,
        1000
    )

    assert result.distance > 0


def test_route_size():

    optimizer = Optimizer()

    clients = create_clients()

    result = optimizer.native.solve(
        clients,
        1000
    )

    assert len(result.route) == len(clients)