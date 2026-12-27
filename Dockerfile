# Use rolling release to get recent Rust version.
FROM ubuntu:rolling

# Install development tools
RUN apt-get update && apt-get install --yes \
        build-essential \
        clang-format \
        clang-tidy \
        cmake \
        git \
        git-lfs \
        python3 \
        rust-all \
    && rm --recursive --force /var/lib/apt/lists/*

# Unprivileged user
USER ubuntu
WORKDIR /home/ubuntu
