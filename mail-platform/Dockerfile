# Rspamd from this source tree with the configuration of the mail platform. Build it with build.sh.
FROM debian:trixie-slim AS build
RUN apt-get update && apt-get install -y --no-install-recommends \
    build-essential cmake ninja-build ragel perl pkg-config \
    libglib2.0-dev libluajit-5.1-dev libpcre2-dev libsqlite3-dev libicu-dev libssl-dev zlib1g-dev \
    libsodium-dev libarchive-dev libmagic-dev libhyperscan-dev libzstd-dev libjemalloc-dev \
    libunwind-dev libfmt-dev libstemmer-dev
COPY . /source
ARG JOBS=6
RUN cmake -S /source -B /build -G Ninja \
        -DCMAKE_BUILD_TYPE=RelWithDebInfo -DCMAKE_INSTALL_PREFIX=/usr -DCONFDIR=/etc/rspamd \
        -DRUNDIR=/run/rspamd -DDBDIR=/var/lib/rspamd -DLOGDIR=/var/log/rspamd \
        -DRSPAMD_USER=_rspamd -DRSPAMD_GROUP=_rspamd \
        -DENABLE_HYPERSCAN=ON -DENABLE_JEMALLOC=ON \
    && DESTDIR=/install ninja -j "$JOBS" -C /build install \
    && { find /install/usr -type f \( -name '*.so' -o -path '*/bin/*' \) -exec strip --strip-debug {} + || true; }

FROM debian:trixie-slim
RUN apt-get update && apt-get install -y --no-install-recommends \
    ca-certificates curl libglib2.0-0t64 libluajit-5.1-2 libpcre2-8-0 libsqlite3-0 libicu76 \
    libssl3t64 zlib1g libsodium23 libarchive13t64 libmagic1t64 libhyperscan5 libzstd1 libjemalloc2 \
    libunwind8 libstemmer0d \
    && rm -rf /var/lib/apt/lists/* \
    && useradd --system --home-dir /var/lib/rspamd --shell /usr/sbin/nologin _rspamd \
    && install -d -o _rspamd -g _rspamd /run/rspamd /var/lib/rspamd /var/log/rspamd
COPY --from=build /install/ /
COPY mail-platform/local.d/ /etc/rspamd/local.d/
RUN echo /usr/lib/rspamd > /etc/ld.so.conf.d/rspamd.conf && ldconfig
USER _rspamd
VOLUME /var/lib/rspamd
EXPOSE 11333 11334
HEALTHCHECK CMD curl -fsS http://127.0.0.1:11333/ping || exit 1
CMD ["rspamd", "-f", "-c", "/etc/rspamd/rspamd.conf"]
