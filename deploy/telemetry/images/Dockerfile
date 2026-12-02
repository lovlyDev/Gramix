FROM postgres:16-alpine@sha256:f2f98726820d0342055351c6e9d36e705f5bfffb3dd53ff556325114b08afb6d AS db
RUN apk add --no-cache --upgrade 'libcrypto3>=3.5.10-r0' 'libssl3>=3.5.10-r0' 'libxml2>=2.13.9-r5'

FROM ghcr.io/umami-software/umami:3.5.0@sha256:b64f40400d77bcadd39cf5c62a1e368c99524ca442024f96e1133355a19a5dbc AS umami
USER root
RUN apk add --no-cache --upgrade 'libcrypto3>=3.5.10-r0' 'libssl3>=3.5.10-r0' 'zlib>=1.4-r0'
USER nextjs
