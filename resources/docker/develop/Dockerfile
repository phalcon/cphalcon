# syntax=docker/dockerfile:1
ARG PHP_VERSION=8.4
# Optional base image digest (sha256:...). If empty, the tag is used.
ARG PHP_DIGEST=

############################################################
# base - runtime image: PHP-FPM + Phalcon runtime extensions
############################################################
FROM php:${PHP_VERSION}-fpm${PHP_DIGEST:+@${PHP_DIGEST}} AS base

ARG UID=1000
ARG GID=1000
ARG USER=phalcon
ARG GROUP=phalcon

SHELL [ "/bin/bash", "-o", "pipefail", "-c" ]

# PIE installs the PECL extensions. It is only available during this step.
# hadolint ignore=DL3008
RUN --mount=type=bind,from=ghcr.io/php/pie:1-bin,source=/pie,target=/usr/local/bin/pie \
    --mount=type=cache,target=/var/cache/apt,sharing=locked \
    --mount=type=cache,target=/var/lib/apt/lists,sharing=locked <<EOT
set -eux
# Add user and group
groupadd -g "${GID}" "${GROUP}"
useradd -l -u "${UID}" -g "${GID}" -d /app "${USER}"
usermod -s /bin/bash "${USER}"
install -d -m 0770 -o "${USER}" -g "${GROUP}" /app
apt-get update
apt-get install -yq --no-install-recommends libfcgi-bin=2.*
# Keep the list of the installed packages. The build packages that
# follow are removed at the end of the extension install.
savedAptMark="$(apt-mark showmanual)"
apt-get install -yq --no-install-recommends \
    libfreetype-dev \
    libicu-dev \
    libjpeg-dev \
    libmagickwand-dev \
    libonig-dev \
    libpng-dev \
    libpq-dev \
    libtool \
    libwebp-dev \
    libxpm-dev \
    libxslt1-dev \
    libyaml-dev \
    libzip-dev \
    unzip
# Install runtime extensions
# (PIE also enables each extension)
if php -r 'exit(PHP_VERSION_ID < 80600 ? 0 : 1);'; then
    # Packagist has only a release candidate of igbinary for PIE
    pie install --no-cache "igbinary/igbinary:^3.2@RC"
    pie install --no-cache apcu/apcu
    pie install --no-cache imagick/imagick
    pie install --no-cache phpredis/phpredis --enable-redis-igbinary
    pie install --no-cache pecl/yaml
else
    # The releases do not compile on PHP 8.6 yet. Use the development
    # branches until there are releases that support PHP 8.6.
    pie install --no-cache igbinary/igbinary:dev-master
    pie install --no-cache apcu/apcu:dev-master
    pie install --no-cache imagick/imagick:dev-master
    pie install --no-cache phpredis/phpredis:dev-develop --enable-redis-igbinary
    pie install --no-cache pecl/yaml:dev-php7
fi
# Configure GD
docker-php-ext-configure gd --with-freetype \
    --with-jpeg=/usr/include/ \
    --with-xpm \
    --with-webp \
    --enable-gd
docker-php-ext-install \
    gd \
    gettext \
    intl \
    mysqli \
    pcntl \
    pdo_mysql \
    pdo_pgsql \
    pgsql \
    xsl \
    zip
# The PHP 8.6 image does not have mbstring (the older images have it for PECL)
if ! php -m | grep -qx mbstring; then
    docker-php-ext-install mbstring
fi
# PHP 8.5 and later have OPcache built in
if ! php -m | grep -qx 'Zend OPcache'; then
    docker-php-ext-install opcache
fi
# Remove the build packages. Keep the libraries that the extensions use.
# The second awk ignores the diversion lines from dpkg-query.
apt-mark auto '.*' > /dev/null
[ -z "${savedAptMark}" ] || apt-mark manual ${savedAptMark}
find /usr/local -type f -executable -exec ldd '{}' ';' \
    | awk '/=>/ { so = $(NF-1); if (index(so, "/usr/local/") == 1) { next }; gsub("^/(usr/)?", "", so); printf "*%s\n", so }' \
    | sort -u \
    | xargs -r dpkg-query --search \
    | awk 'sub(":$", "", $1) { print $1 }' \
    | sort -u \
    | xargs -r apt-mark manual
apt-get purge -yq --auto-remove -o APT::AutoRemove::RecommendsImportant=false
# Production php.ini
cp -p /usr/local/etc/php/php.ini-production /usr/local/etc/php/php.ini
sed -i -e "s/;error_log = syslog/error_log = \/proc\/self\/fd\/2/" /usr/local/etc/php/php.ini
# FPM logging + pid
sed -i -e "/error_log = .*/c\error_log = \/proc\/self\/fd\/2" /usr/local/etc/php-fpm.conf
sed -i -e "/;pid = .*/c\pid = /run/php/php-fpm.pid" /usr/local/etc/php-fpm.conf
# FPM pool
sed -i -e "s/^;clear_env = no$/clear_env = no/" /usr/local/etc/php-fpm.d/www.conf
sed -i -e "s/;owner = www-data/owner = ${USER}/g" /usr/local/etc/php-fpm.d/www.conf
sed -i -e "s/;user = www-data/user = ${USER}/g" /usr/local/etc/php-fpm.d/www.conf
sed -i -e "s/;group = www-data/group = ${GROUP}/g" /usr/local/etc/php-fpm.d/www.conf
# Healthcheck script
curl -fsSL --retry 3 -o /usr/local/bin/php-fpm-healthcheck \
    https://raw.githubusercontent.com/renatomefi/php-fpm-healthcheck/master/php-fpm-healthcheck
chown "${USER}:${GROUP}" /usr/local/bin/php-fpm-healthcheck
chmod 0770 /usr/local/bin/php-fpm-healthcheck
# The status page is a pool setting. From PHP 8.6, zz-docker.conf has no [www] section.
sed -i -e "s/^;pm.status_path = \/status$/pm.status_path = \/status/" /usr/local/etc/php-fpm.d/www.conf
# Pid dir
install -d -m 0770 -o "${USER}" -g "${GROUP}" /run/php
# Cleanup
rm -rf /tmp/* /var/tmp/*
EOT

HEALTHCHECK --interval=5s --timeout=1s \
    CMD php-fpm-healthcheck || exit 1

############################################################
# dev - compile + local development environment (non-root)
############################################################
FROM base AS dev

ARG USER=phalcon
ARG GROUP=phalcon

ENV LANG=en_US.UTF-8 \
    LANGUAGE=en_US.UTF-8 \
    LC_ALL=en_US.UTF-8 \
    COMPOSER_HOME=/app/.composer \
    COMPOSER_ALLOW_SUPERUSER=1

# hadolint ignore=DL3022
COPY --from=composer/composer:2 --chmod=0755 /usr/bin/composer /usr/bin/composer
COPY --chown=${USER}:${GROUP} resources/docker/develop/.bashrc /app/.bashrc
COPY resources/docker/develop/extra.ini /usr/local/etc/php/conf.d/extra.ini

SHELL [ "/bin/bash", "-o", "pipefail", "-c" ]

# PIE installs the PECL extensions. It is only available during this step.
# hadolint ignore=DL3008
RUN --mount=type=bind,from=ghcr.io/php/pie:1-bin,source=/pie,target=/usr/local/bin/pie \
    --mount=type=cache,target=/var/cache/apt,sharing=locked \
    --mount=type=cache,target=/var/lib/apt/lists,sharing=locked <<EOT
set -eux
# Toolchain (zephir build) + dev utilities
apt-get update
apt-get install -yq --no-install-recommends \
    autoconf \
    dpkg-dev \
    file \
    g++ \
    gcc \
    git \
    libc-dev \
    libgmp-dev \
    libmemcached-dev \
    libtool \
    locales \
    make \
    nano \
    pkg-config \
    re2c \
    sudo \
    unzip \
    wget \
    zip \
    zlib1g-dev
# Dev/test extensions
# (PIE also enables each extension)
docker-php-ext-install gmp
if php -r 'exit(PHP_VERSION_ID < 80600 ? 0 : 1);'; then
    pie install --no-cache msgpack/msgpack-php
    pie install --no-cache php-memcached/php-memcached
    pie install --no-cache xdebug/xdebug
else
    # The releases do not compile on PHP 8.6 yet. Use the development
    # branches until there are releases that support PHP 8.6.
    pie install --no-cache msgpack/msgpack-php:dev-master
    pie install --no-cache php-memcached/php-memcached:dev-master
    # Only an alpha of Xdebug supports PHP 8.6
    pie install --no-cache "xdebug/xdebug:^3.6@alpha"
fi
#    zephir_parser
# Locales for gettext/Translate tests
sed -i -e 's/# de_DE.UTF-8 UTF-8/de_DE.UTF-8 UTF-8/' /etc/locale.gen
sed -i -e 's/# el_GR.UTF-8 UTF-8/el_GR.UTF-8 UTF-8/' /etc/locale.gen
sed -i -e 's/# en_US.UTF-8 UTF-8/en_US.UTF-8 UTF-8/' /etc/locale.gen
sed -i -e 's/# es_ES.UTF-8 UTF-8/es_ES.UTF-8 UTF-8/' /etc/locale.gen
sed -i -e 's/# ru_RU.UTF-8 UTF-8/ru_RU.UTF-8 UTF-8/' /etc/locale.gen
dpkg-reconfigure --frontend=noninteractive locales
update-locale LANG=en_US.UTF-8
# Unlimited memory for builds/tests
echo 'memory_limit = -1' > /usr/local/etc/php/conf.d/zz-memory.ini
# Passwordless sudo for the phalcon group
echo "%${GROUP} ALL=(ALL) NOPASSWD:ALL" > /etc/sudoers.d/phalcon
chmod 0440 /etc/sudoers.d/phalcon
# Composer home owned by the user
mkdir -p "${COMPOSER_HOME}"
chown -R "${USER}:${GROUP}" "${COMPOSER_HOME}"
# Make the dirs `make install` writes to (extension dir + headers) writable so `cpl` installs as the user
chown -R "${USER}:${GROUP}" "$(php-config --extension-dir)" "$(php-config --include-dir)" /usr/local/etc/php/conf.d
# Own the WORKDIR so the user can create `.zephir`/`ext` dirs during `zephir build`
mkdir -p /srv
chown "${USER}:${GROUP}" /srv
# Cleanup
rm -rf /tmp/* /var/tmp/*
EOT

WORKDIR /srv
USER ${USER}

############################################################
# bench - benchmark runner: no Xdebug, no compile toolchain
############################################################
FROM base AS bench

ARG USER=phalcon

# Temp files go to the mounted work folder, not to /tmp
ENV TMPDIR=/srv/.local/bench/temp

COPY resources/docker/develop/bench.ini /usr/local/etc/php/conf.d/zz-bench.ini

SHELL [ "/bin/bash", "-o", "pipefail", "-c" ]

# hadolint ignore=DL3008
RUN --mount=type=cache,target=/var/cache/apt,sharing=locked \
    --mount=type=cache,target=/var/lib/apt/lists,sharing=locked <<EOT
set -eux
# Profilers and the interpreters for their report scripts
apt-get update
apt-get install -yq --no-install-recommends \
    perl \
    python3 \
    valgrind
# Cleanup
rm -rf /tmp/* /var/tmp/*
EOT

WORKDIR /srv
USER ${USER}

############################################################
# phalcon - compile the extension (.so) for the prod image
############################################################
FROM dev AS phalcon

ARG USER=phalcon
ARG GROUP=phalcon

COPY --chown=${USER}:${GROUP} ./ /srv

RUN --mount=type=cache,target=/app/.composer/cache,uid=1000,gid=1000 <<EOT
set -eux
rm -rf /srv/vendor
# Cleanup from any previous (host) build
find /srv -type f -iname '*.dep' -exec rm -f {} \;
# Use the Zephir version from composer.lock. Stop if it is not there.
composer show --locked --no-ansi phalcon/zephir | grep -q '^versions : \* [0-9]'
composer global require "phalcon/zephir:$(composer show --locked --no-ansi phalcon/zephir | sed -n 's/^versions : \* //p')"
"${COMPOSER_HOME}/vendor/bin/zephir" fullclean
"${COMPOSER_HOME}/vendor/bin/zephir" build
cat compile-errors.log
# Stage the compiled extension at its final path for the prod image
install -D -p /srv/ext/modules/phalcon.so "/app/.dist$(php-config --extension-dir)/phalcon.so"
EOT

############################################################
# prod - minimal runtime image shipping the compiled .so
############################################################
FROM base AS prod

ARG PHP_VERSION=8.4
ARG PHALCON_VERSION="v7.0.0alpha1"
ARG USER=phalcon

ENV PATH=/app/bin:/app:${PATH} \
    PHP_VERSION=${PHP_VERSION} \
    PHALCON_VERSION=${PHALCON_VERSION}

LABEL org.opencontainers.image.title="Phalcon ${PHALCON_VERSION} with php ${PHP_VERSION}"
LABEL org.opencontainers.image.description="Docker image including Phalcon and PHP on Debian Bookworm"
LABEL org.opencontainers.image.authors="Phalcon Team <team@phalcon.io>"
LABEL org.opencontainers.image.vendor="Phalcon PHP Framework"
LABEL org.opencontainers.image.licenses="BSD-3-Clause"
LABEL org.opencontainers.image.version="${PHALCON_VERSION}-php${PHP_VERSION}"
LABEL org.opencontainers.image.url="https://github.com/phalcon/cphalcon/tree/${PHALCON_VERSION}/resources/docker/develop/Dockerfile"
LABEL org.opencontainers.image.source="https://github.com/phalcon/cphalcon/"

COPY --from=phalcon /app/.dist/ /

SHELL [ "/bin/bash", "-o", "pipefail", "-c" ]

RUN --mount=type=cache,target=/var/cache/apt,sharing=locked \
    --mount=type=cache,target=/var/lib/apt/lists,sharing=locked <<EOT
set -eux
# Enable the extension
echo "extension=phalcon.so" > /usr/local/etc/php/conf.d/70-phalcon.ini
# Cleanup
apt-get autoremove --purge -y curl
rm -rf /tmp/* /var/tmp/* /srv
EOT

WORKDIR /app
USER ${USER}
