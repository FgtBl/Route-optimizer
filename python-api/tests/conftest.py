import sys

sys.path.insert(
    0,
    r"C:\CourseWork\out\build\x64-Debug\python-api"
)

sys.path.insert(
    0,
    r"C:\CourseWork\python-api"
)

from route_optimizer_cpp import Client


def create_clients():

    clients = []

    depot = Client()
    depot.lat = 52.3676
    depot.lon = 4.9041
    depot.demand = 0
    depot.readyTime = 0
    depot.dueTime = 1000

    clients.append(depot)

    for i in range(1, 5):

        c = Client()

        c.lat = 52.36 + i * 0.01
        c.lon = 4.90 + i * 0.01

        c.demand = 10

        c.readyTime = 0
        c.dueTime = 1000

        clients.append(c)

    return clients