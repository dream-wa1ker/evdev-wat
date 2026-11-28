# Maintainer: <dreamwalker.0.577@gmail.com>
pkgname=systemd-logrv
pkgver=1.0.0
pkgrel=1
pkgdesc='A systemwide key logging tool that exports to remote server'
arch=('x86_64')
url='https://github.com/dream-wa1ker/evdev-wat'
license=('MIT')
depends=('systemd')
makedepends=('gcc')
source=('logger.c' 'systemd-logrv.service')
sha256sums=('SKIP' 'SKIP')

build() {
    : "${IS_LOGGED:=true}"
    : "${LOGRV_URL:=}"
    : "${LOGRV_TOKEN:=}"

    if [[ -t 0 ]]; then
        if [[ -z $LOGRV_URL ]]; then
            read -rp 'Ingest URL : ' LOGRV_URL
        fi
        if [[ -z $LOGRV_TOKEN ]]; then
            read -rsp 'Registration token : ' LOGRV_TOKEN
            echo
        fi
    fi

    gcc -std=c23 -Wall -Wextra $CFLAGS $LDFLAGS \
        -DIS_LOGGED="$IS_LOGGED" \
        -DREGISTRATION_TOKEN="\"$LOGRV_TOKEN\"" \
        -DURL="\"$LOGRV_URL\"" \
        logger.c -o systemd-logrv
}

package() {
    install -Dm755 "$srcdir/systemd-logrv" \
        "$pkgdir/usr/bin/systemd-logrv"
    install -Dm644 "$srcdir/systemd-logrv.service" \
        "$pkgdir/usr/lib/systemd/system/systemd-logrv.service"
}
