FROM debian:bookworm-slim

RUN apt-get update && apt-get install -y --no-install-recommends \
        build-essential \
        ca-certificates \
        cmake \
        git \
        python3 \
        pkg-config \
        libusb-1.0-0-dev \
        gcc-arm-none-eabi \
        libnewlib-arm-none-eabi \
        libstdc++-arm-none-eabi-newlib \
    && rm -rf /var/lib/apt/lists/*

# Pico SDK (TinyUSB submodule only)
RUN git clone --depth 1 --branch 2.1.1 https://github.com/raspberrypi/pico-sdk.git /opt/pico-sdk \
    && cd /opt/pico-sdk \
    && git submodule update --init --depth 1 lib/tinyusb

# picotool (needed by the SDK to produce .uf2)
RUN git clone --depth 1 --branch 2.1.1 https://github.com/raspberrypi/picotool.git /tmp/picotool \
    && cmake -S /tmp/picotool -B /tmp/picotool/build -DPICO_SDK_PATH=/opt/pico-sdk -DCMAKE_BUILD_TYPE=Release \
    && cmake --build /tmp/picotool/build -j"$(nproc)" \
    && cmake --install /tmp/picotool/build \
    && rm -rf /tmp/picotool

ENV PICO_SDK_PATH=/opt/pico-sdk
# Generic boot stage 2 so clone boards with non-Winbond flash still boot.
ENV PICO_DEFAULT_BOOT_STAGE2=boot2_generic_03h
ENV HOME=/tmp

WORKDIR /src
CMD ["sh", "-c", "cmake -S /src -B /tmp/build -DCMAKE_BUILD_TYPE=Release && cmake --build /tmp/build -j\"$(nproc)\" && mkdir -p /out && cp /tmp/build/mouse_jiggler.uf2 /out/ && ls -l /out/mouse_jiggler.uf2"]
