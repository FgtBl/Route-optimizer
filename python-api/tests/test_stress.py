import random

from route_optimizer import Optimizer
from route_optimizer_cpp import Client


def build_clients(count):

    clients = []

    for i in range(count):

        c = Client()

        c.lat = random.uniform(
            50,
            60
        )

        c.lon = random.uniform(
            20,
            40
        )

        c.demand = random.randint(
            1,
            20
        )

        c.readyTime = 0
        c.dueTime = 1000

        clients.append(c)

    return clients

def test_10_clients():

    optimizer = Optimizer()

    clients = build_clients(10)

    result = optimizer.native.solve(
        clients,
        1000
    )

    assert len(result.route) == 10

def test_50_clients():

    optimizer = Optimizer()

    clients = build_clients(50)

    result = optimizer.native.solve(
        clients,
        5000
    )

    assert len(result.route) == 50

def test_100_clients():

    optimizer = Optimizer()

    clients = build_clients(100)

    result = optimizer.native.solve(
        clients,
        10000
    )

    assert len(result.route) == 100

def test_200_clients():

    optimizer = Optimizer()

    clients = build_clients(200)

    result = optimizer.native.solve(
        clients,
        20000
    )

    assert len(result.route) == 200

def test_multiple_runs():

    optimizer = Optimizer()

    for _ in range(10):

        clients = build_clients(30)

        result = optimizer.native.solve(
            clients,
            5000
        )

        assert result.distance > 0

