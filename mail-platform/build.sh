#!/bin/sh
# Builds the committed state of this branch. The archive has Unix line ends, also on Windows.
set -eu
cd "$(dirname "$0")/.."
git -c core.autocrlf=false archive HEAD | docker build --build-arg JOBS="${JOBS:-6}" -t mail-rspamd:local -f mail-platform/Dockerfile -
