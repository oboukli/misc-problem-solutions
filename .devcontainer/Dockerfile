# Copyright (c) Omar Boukli-Hacene. All rights reserved.
# Distributed under an MIT-style license that can be
# found in the LICENSE file.

# SPDX-License-Identifier: MIT

FROM mcr.microsoft.com/devcontainers/cpp:ubuntu26.04

ARG DEBIAN_FRONTEND=noninteractive

SHELL ["/bin/bash", "-euxo", "pipefail", "-c"]

RUN <<'EOT' bash
apt-get update

apt-get install \
  --assume-yes \
  --quiet \
  ca-certificates \
  doxygen \
  g++-16 \
  gcc-16 \
  gnupg \
  wget

wget --quiet --output-document=- \
  https://apt.llvm.org/llvm-snapshot.gpg.key \
  | gpg --dearmor --output /usr/share/keyrings/llvm-toolchain-23.gpg

printf '%s\n' \
  'deb [signed-by=/usr/share/keyrings/llvm-toolchain-23.gpg] https://apt.llvm.org/resolute/ llvm-toolchain-resolute-23 main' \
  > /etc/apt/sources.list.d/llvm-toolchain-23.list

apt-get update

apt-get install \
  --assume-yes \
  --quiet \
  clang-23 \
  clangd-23 \
  clang-tools-23 \
  libc++-23 \
  libc++-23-dev \
  libc++abi-23-dev \
  libclang-rt-23-dev \
  lld-23 \
  llvm-23

apt-get clean --assume-yes

rm -rf /tmp/*
rm -rf /var/tmp/*
rm -rf /var/log/*
rm -rf /var/lib/apt/lists/*

update-alternatives --install /usr/bin/cc cc /usr/bin/clang-23 100
update-alternatives --install /usr/bin/c++ c++ /usr/bin/clang++-23 100
update-alternatives --install /usr/bin/ld ld /usr/bin/lld-23 100

sudo update-alternatives --install /usr/bin/gcc gcc /usr/bin/gcc-16 160
sudo update-alternatives --install /usr/bin/g++ g++ /usr/bin/g++-16 160

EOT
