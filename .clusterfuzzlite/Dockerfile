FROM gcr.io/oss-fuzz-base/base-builder
RUN apt-get update && apt-get install -y cmake pkg-config libfreetype-dev libfontconfig-dev libxml2-dev libssl-dev zlib1g-dev
COPY . $SRC/podofo
WORKDIR $SRC/podofo
COPY .clusterfuzzlite/build.sh $SRC/
