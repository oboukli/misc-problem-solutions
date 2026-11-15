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
  --no-install-recommends \
  --quiet \
  ca-certificates \
  cloc \
  curl \
  doxygen \
  g++-16 \
  gcc-16 \
  gnupg

curl \
  --fail \
  --location \
  --silent \
  --show-error \
  --proto '=https' \
  --tlsv1.2 \
  --connect-timeout 10 \
  --max-time 60 \
  --retry 3 \
  --output /tmp/llvm-snapshot.gpg.asc \
  https://apt.llvm.org/llvm-snapshot.gpg.key

gpg \
  --dearmor \
  --batch \
  --yes \
  --output /tmp/llvm-snapshot.gpg \
  /tmp/llvm-snapshot.gpg.asc

EXPECTED_FINGERPRINT=6084F3CF814B57C1CF12EFD515CF4D18AF4F7421

ACTUAL_FINGERPRINT="$(gpg \
  --show-keys \
  --with-colons /tmp/llvm-snapshot.gpg \
  | awk -F: '$1 == "fpr" { print $10; exit }')"

test "${ACTUAL_FINGERPRINT}" = "${EXPECTED_FINGERPRINT}"

install -m 0644 \
  /tmp/llvm-snapshot.gpg \
  /usr/share/keyrings/llvm-toolchain-23.gpg

printf '%s\n' \
  'deb [signed-by=/usr/share/keyrings/llvm-toolchain-23.gpg] https://apt.llvm.org/resolute/ llvm-toolchain-resolute-23 main' \
  > /etc/apt/sources.list.d/llvm-toolchain-23.list

apt-get update

apt-get install \
  --assume-yes \
  --no-install-recommends \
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

rm -f /tmp/llvm-snapshot.gpg.asc /tmp/llvm-snapshot.gpg
rm -rf /var/lib/apt/lists/*

update-alternatives --install /usr/bin/cc cc /usr/bin/clang-23 100
update-alternatives --install /usr/bin/c++ c++ /usr/bin/clang++-23 100
update-alternatives --install /usr/bin/ld ld /usr/bin/lld-23 100

update-alternatives --install /usr/bin/gcc gcc /usr/bin/gcc-16 160
update-alternatives --install /usr/bin/g++ g++ /usr/bin/g++-16 160

EOT
