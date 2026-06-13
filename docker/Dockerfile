# =========================
# Stage 1: Builder
# =========================

FROM ubuntu:24.04 AS builder

ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get update && apt-get install -y \
    build-essential \
    cmake \
    git \
    python3 \
    python3-dev \
    python3-pip \
    pybind11-dev \
    ocl-icd-opencl-dev \
    opencl-headers \
    pkg-config

WORKDIR /app

COPY . .

RUN rm -rf build
RUN rm -rf docker-build

RUN mkdir -p docker-build

WORKDIR /app/docker-build

RUN cmake ..
RUN cmake --build . -j$(nproc)

# =========================
# Stage 2: Runtime
# =========================

FROM ubuntu:24.04

ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get update && apt-get install -y \
    python3 \
    python3-pip \
    ocl-icd-libopencl1 \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app

COPY --from=builder /app /app

RUN pip3 install --break-system-packages \
    numpy \
    pandas \
    plotly \
    folium \
    pytest

ENV PYTHONPATH=/app/python-api

HEALTHCHECK \
    --interval=30s \
    --timeout=10s \
    CMD python3 --version || exit 1

ENTRYPOINT ["python3"]