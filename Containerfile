FROM fedora:latest AS build
RUN dnf install -y cmake gcc-c++ qt6-qtbase-devel && dnf clean all
WORKDIR /src
COPY . .
RUN cmake -S . -B /build -DCMAKE_BUILD_TYPE=Release \
    && cmake --build /build -j \
    && cmake --build /build --target package
RUN gcc --version

FROM build AS test
RUN useradd -m tester && chown -R tester /build
USER tester
RUN ctest --test-dir /build --output-on-failure -V

FROM fedora:latest AS runtime-check
RUN dnf install -y qt6-qtbase && dnf clean all
COPY --from=build /build/more-stickers-*.tar.gz /pkg/
RUN mkdir /opt/stk && tar -xzf /pkg/*.tar.gz -C /opt/stk
RUN ! ldd /opt/stk/bin/* | grep "not found"
RUN tar tzf /pkg/more-stickers-*.tar.gz
RUN /opt/stk/bin/sticker-config --paths
RUN timeout 2 /opt/stk/bin/sticker-feed | head -n1 | grep -q '"status":"no_active_profile"'
RUN printf '#!/bin/sh\necho "$@"\n' > /usr/local/bin/qs && chmod +x /usr/local/bin/qs
RUN /opt/stk/bin/sticker-overlay