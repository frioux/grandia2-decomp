# Build environment: MIPS binutils, splat, m2c and what the i386 ee-gcc
# compilers need to run. The compilers are 32-bit x86 Linux binaries, so the
# image is linux/amd64.
FROM --platform=linux/amd64 docker.io/library/ubuntu:24.04

RUN dpkg --add-architecture i386 && apt-get update && \
    DEBIAN_FRONTEND=noninteractive apt-get install -y --no-install-recommends \
        binutils-mips-linux-gnu cpp libc6:i386 make python3 python3-venv \
        python3-pip ca-certificates curl xz-utils && \
    rm -rf /var/lib/apt/lists/*

# splat (disassembly and linker scripts) and m2c (first-draft C), pinned
ARG M2C_COMMIT=708d2d2cb2698f091a92492b328f73b24209f72d
RUN python3 -m venv /opt/venv && \
    /opt/venv/bin/pip install --no-cache-dir "splat64[mips]==0.50.1" \
        "https://github.com/matt-kempster/m2c/archive/${M2C_COMMIT}.tar.gz"
ENV PATH="/opt/venv/bin:${PATH}"

# for the build's own tools written in C (tools/fast/g2cc.c)
RUN apt-get update && \
    DEBIAN_FRONTEND=noninteractive apt-get install -y --no-install-recommends gcc libc6-dev && \
    rm -rf /var/lib/apt/lists/*

WORKDIR /grandia2
