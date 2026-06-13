from route_optimizer import Optimizer
from conftest import create_clients


def test_route_has_unique_clients():

    optimizer = Optimizer()

    clients = create_clients()

    result = optimizer.native.solve(
        clients,
        1000
    )

    assert len(result.route) == len(
        set(result.route)
    )


def test_route_contains_all_clients():

    optimizer = Optimizer()

    clients = create_clients()

    result = optimizer.native.solve(
        clients,
        1000
    )

    expected = set(
        range(len(clients))
    )

    actual = set(result.route)

    assert actual == expected


def test_route_not_empty():

    optimizer = Optimizer()

    clients = create_clients()

    result = optimizer.native.solve(
        clients,
        1000
    )

    assert len(result.route) > 0