# The build environment: compilers for Linux and Windows, SDL2 for both, Python with Pillow (the menu font is drawn during the build).
# build.sh creates this image when it's missing.
FROM docker.io/library/debian:12
RUN apt-get update && apt-get install -y --no-install-recommends g++ make python3 python3-pil libsdl2-dev \
        gcc-mingw-w64-x86-64 g++-mingw-w64-x86-64 curl ca-certificates \
    && rm -rf /var/lib/apt/lists/*
ARG SDL2_VERSION=2.32.10
ARG SDL2_SHA256=83a5d74012311edc3c0d40ea6faecbe57ad692aa033fa5dc273cc937e3938ff2
RUN curl -fsSL -o /tmp/sdl2.tar.gz \
        https://github.com/libsdl-org/SDL/releases/download/release-${SDL2_VERSION}/SDL2-devel-${SDL2_VERSION}-mingw.tar.gz \
    && echo "${SDL2_SHA256}  /tmp/sdl2.tar.gz" | sha256sum -c - \
    && mkdir -p /opt/sdl2-mingw && tar xzf /tmp/sdl2.tar.gz -C /tmp \
    && cp -r /tmp/SDL2-${SDL2_VERSION}/x86_64-w64-mingw32/. /opt/sdl2-mingw/ \
    && cp /tmp/SDL2-${SDL2_VERSION}/LICENSE.txt /opt/sdl2-mingw/LICENSE-SDL2.txt \
    && cp /tmp/SDL2-${SDL2_VERSION}/README-SDL.txt /opt/sdl2-mingw/README-SDL.txt \
    && rm -rf /tmp/sdl2.tar.gz /tmp/SDL2-${SDL2_VERSION}
