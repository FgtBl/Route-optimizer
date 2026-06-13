#pragma once

#include <CL/opencl.hpp>
#include <string>
#include <vector>

namespace opencl
{

class OpenCLManager
{
public:

    OpenCLManager();

    bool initialize();

    bool isAvailable() const;

    std::vector<float> evaluateFitness(
        const std::vector<int>& populationRoutes,
        const std::vector<float>& coordinates,
        const std::vector<float>& demands,
        const std::vector<float>& readyTimes,
        const std::vector<float>& dueTimes,
        float vehicleCapacity,
        int populationSize,
        int cityCount
    );

private:

    bool initialized_ = false;

    cl::Platform platform_;
    cl::Device device_;
    cl::Context context_;
    cl::CommandQueue queue_;

    cl::Program program_;
    cl::Kernel fitnessKernel_;

    std::string loadKernel(
        const std::string& path
    );
};

}