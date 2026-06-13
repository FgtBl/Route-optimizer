__kernel void evaluateFitness(
    __global const int* routes,
    __global const float* coords,
    __global const float* demands,
    __global const float* readyTimes,
    __global const float* dueTimes,
    __global float* fitness,
    float vehicleCapacity,
    int cityCount
)
{
    int chromosomeId =
        get_global_id(0);

    int offset =
        chromosomeId * cityCount;

    float totalDistance = 0.0f;
    float currentTime = 0.0f;
    float totalLoad = 0.0f;
    float penalty = 0.0f;

    for (
        int i = 0;
        i < cityCount;
        ++i
    )
    {
        int current =
            routes[offset + i];

        int next =
            routes[
                offset +
                ((i + 1) % cityCount)
            ];

        float ax =
            coords[current * 2];

        float ay =
            coords[current * 2 + 1];

        float bx =
            coords[next * 2];

        float by =
            coords[next * 2 + 1];

        float dx = ax - bx;
        float dy = ay - by;

        float segmentDistance =
            sqrt(dx * dx + dy * dy);

        totalDistance +=
            segmentDistance;

        currentTime +=
            segmentDistance;

        totalLoad +=
            demands[current];

        if (
            currentTime <
            readyTimes[current]
        )
        {
            currentTime =
                readyTimes[current];
        }

        if (
            currentTime >
            dueTimes[current]
        )
        {
            penalty +=
                (currentTime -
                 dueTimes[current])
                * 1000.0f;
        }
    }

    if (
        totalLoad >
        vehicleCapacity
    )
    {
        penalty +=
            (totalLoad -
             vehicleCapacity)
            * 10000.0f;
    }

    fitness[chromosomeId] =
        totalDistance + penalty;
}