# ============================================================
# Stage 1: Build
# ============================================================
FROM ubuntu:24.04 AS builder

ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get update && apt-get install -y \
    build-essential \
    cmake \
    git \
    libssl-dev \
    qt6-base-dev \
    libgl1-mesa-dev \
    && rm -rf /var/lib/apt/lists/*

RUN git clone --branch v3.4.0 --depth 1 \
    https://github.com/catchorg/Catch2.git /opt/Catch2

WORKDIR /app

COPY CMakeLists.txt .
COPY src/ ./src/
COPY tests/ ./tests/

RUN cmake -S . -B build \
    -DCMAKE_BUILD_TYPE=Release \
    && cmake --build build --parallel

# ============================================================
# Stage 2: Runtime (no build tools, no temp files)
# ============================================================
FROM ubuntu:24.04

ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get update && apt-get install -y \
    libssl3 \
    libqt6core6 \
    libqt6widgets6 \
    libqt6gui6 \
    libgl1-mesa-glx \
    && rm -rf /var/lib/apt/lists/*

COPY --from=builder /app/build/file_encryptor          /app/file_encryptor
COPY --from=builder /app/build/tests/test_encryptor    /app/tests/test_encryptor
COPY --from=builder /app/build/tests/test_filemanager  /app/tests/test_filemanager
COPY --from=builder /app/build/tests/scenario1         /app/tests/scenario1
COPY --from=builder /app/build/tests/scenario2         /app/tests/scenario2

WORKDIR /app

COPY entrypoint.sh /app/entrypoint.sh
RUN chmod +x /app/entrypoint.sh

ENTRYPOINT ["/app/entrypoint.sh"]
CMD ["tests"]
