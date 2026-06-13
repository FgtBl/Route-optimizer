#include <pybind11/pybind11.h>
#include <pybind11/stl.h>

#include "ga/optimizer_wrapper.hpp"
#include "ga/route_result.hpp"
#include "ga/client.hpp"
namespace py = pybind11;

PYBIND11_MODULE(route_optimizer_cpp, m)
{
    py::class_<ga::RouteResult>(
        m,
        "RouteResult"
    )
        .def(py::init<>())

        .def_readwrite(
            "route",
            &ga::RouteResult::route
        )

        .def_readwrite(
            "distance",
            &ga::RouteResult::distance
        );
py::class_<ga::Client>(
    m,
    "Client"
)
.def(py::init<>())

.def_readwrite(
    "lat",
    &ga::Client::lat
)

.def_readwrite(
    "lon",
    &ga::Client::lon
)

.def_readwrite(
    "demand",
    &ga::Client::demand
)

.def_readwrite(
    "readyTime",
    &ga::Client::readyTime
)

.def_readwrite(
    "dueTime",
    &ga::Client::dueTime
);
py::class_<ga::OptimizerWrapper>(
    m,
    "Optimizer"
)
.def(py::init<>())

.def(
    "solve",
    &ga::OptimizerWrapper::solve,
    py::arg("clients"),
    py::arg("vehicle_capacity")
);
}