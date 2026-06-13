#include "opencl/opencl_manager.hpp"

#include <fstream>
#include <iostream>
#include <sstream>

namespace opencl
{

    std::string OpenCLManager::loadKernel(
        const std::string& path
    )
    {
        std::ifstream file(path);

        if (!file.is_open())
        {
            std::cerr
                << "Cannot open kernel: "
                << path
                << std::endl;

            return "";
        }

        std::stringstream ss;
        ss << file.rdbuf();

        return ss.str();
    }

    OpenCLManager::OpenCLManager()
    {
        initialize();
    }

    bool OpenCLManager::initialize()
    {
        try
        {
            std::vector<cl::Platform> platforms;

            cl::Platform::get(&platforms);

            if (platforms.empty())
                return false;

            platform_ = platforms[0];

            std::vector<cl::Device> devices;

            platform_.getDevices(
                CL_DEVICE_TYPE_GPU,
                &devices
            );

            if (devices.empty())
                return false;

            device_ = devices[0];

            context_ =
                cl::Context(device_);

            queue_ =
                cl::CommandQueue(
                    context_,
                    device_
                );

            auto source =
                loadKernel(
                    "C:/CourseWork/cpp-core/kernels/fitness.cl"
                );

            if (source.empty())
            {
                initialized_ = false;
                return false;
            }

            cl::Program::Sources sources;

            sources.push_back(
                { source.c_str(),
                 source.length() }
            );

            program_ =
                cl::Program(
                    context_,
                    sources
                );

            program_.build({ device_ });

            fitnessKernel_ =
                cl::Kernel(
                    program_,
                    "evaluateFitness"
                );

            initialized_ = true;

            return true;
        }
        catch (const std::exception& e)
        {
            std::cerr
                << e.what()
                << std::endl;

            initialized_ = false;

            return false;
        }
    }

    bool OpenCLManager::isAvailable() const
    {
        return initialized_;
    }

    std::vector<float>
        OpenCLManager::evaluateFitness(
            const std::vector<int>& populationRoutes,
            const std::vector<float>& coordinates,
            const std::vector<float>& demands,
            const std::vector<float>& readyTimes,
            const std::vector<float>& dueTimes,
            float vehicleCapacity,
            int populationSize,
            int cityCount
        )
    {
        std::vector<float> result(populationSize);

        cl::Buffer routesBuffer(
            context_,
            CL_MEM_READ_ONLY | CL_MEM_COPY_HOST_PTR,
            sizeof(int) * populationRoutes.size(),
            (void*)populationRoutes.data()
        );

        cl::Buffer coordsBuffer(
            context_,
            CL_MEM_READ_ONLY | CL_MEM_COPY_HOST_PTR,
            sizeof(float) * coordinates.size(),
            (void*)coordinates.data()
        );

        cl::Buffer demandBuffer(
            context_,
            CL_MEM_READ_ONLY | CL_MEM_COPY_HOST_PTR,
            sizeof(float) * demands.size(),
            (void*)demands.data()
        );

        cl::Buffer readyBuffer(
            context_,
            CL_MEM_READ_ONLY | CL_MEM_COPY_HOST_PTR,
            sizeof(float) * readyTimes.size(),
            (void*)readyTimes.data()
        );

        cl::Buffer dueBuffer(
            context_,
            CL_MEM_READ_ONLY | CL_MEM_COPY_HOST_PTR,
            sizeof(float) * dueTimes.size(),
            (void*)dueTimes.data()
        );

        cl::Buffer fitnessBuffer(
            context_,
            CL_MEM_WRITE_ONLY,
            sizeof(float) * populationSize
        );

        fitnessKernel_.setArg(0, routesBuffer);
        fitnessKernel_.setArg(1, coordsBuffer);
        fitnessKernel_.setArg(2, demandBuffer);
        fitnessKernel_.setArg(3, readyBuffer);
        fitnessKernel_.setArg(4, dueBuffer);
        fitnessKernel_.setArg(5, fitnessBuffer);
        fitnessKernel_.setArg(6, vehicleCapacity);
        fitnessKernel_.setArg(7, cityCount);

        queue_.enqueueNDRangeKernel(
            fitnessKernel_,
            cl::NullRange,
            cl::NDRange(populationSize)
        );

        queue_.finish();

        queue_.enqueueReadBuffer(
            fitnessBuffer,
            CL_TRUE,
            0,
            sizeof(float) * populationSize,
            result.data()
        );

        return result;
    }

}