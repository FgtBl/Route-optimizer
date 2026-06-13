import math


def route_length(
    points,
    route
):

    total = 0.0

    for i in range(len(route) - 1):

        ax, ay = points[route[i]]
        bx, by = points[route[i + 1]]

        total += math.sqrt(
            (ax - bx) ** 2 +
            (ay - by) ** 2
        )

    return total