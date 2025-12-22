FROM debian:stable-slim


RUN apt-get update && apt-get install -y \
    g++ \
    gcc \
    make \
    gdb \
    && apt-get clean \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app

ENTRYPOINT ["/bin/bash"]
