#include <CL/opencl.hpp>

#include <iostream>

int main()
{
    std::vector<cl::Platform> platforms;

    cl::Platform::get(&platforms);

    std::cout
        << "Platforms: "
        << platforms.size()
        << std::endl;

    for(auto& platform : platforms)
    {
        std::cout
            << platform.getInfo<CL_PLATFORM_NAME>()
            << std::endl;
    }

    return 0;
}