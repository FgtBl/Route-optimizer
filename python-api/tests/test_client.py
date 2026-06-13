from route_optimizer_cpp import Client


def test_client_creation():

    client = Client()

    client.lat = 10
    client.lon = 20

    assert client.lat == 10
    assert client.lon == 20


def test_client_demand():

    client = Client()

    client.demand = 150

    assert client.demand == 150


def test_client_time_window():

    client = Client()

    client.readyTime = 50
    client.dueTime = 300

    assert client.readyTime == 50
    assert client.dueTime == 300