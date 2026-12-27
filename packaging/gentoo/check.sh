#!/bin/bash
set -euxo pipefail
mkdir -p /etc/portage/repos.conf
printf '[reddit-linux]\nlocation = /overlay\nauto-sync = no\n' > /etc/portage/repos.conf/reddit-linux.conf
eselect profile set default/linux/amd64/23.0/desktop
export MAKEOPTS=-j2
emerge --getbinpkgonly --binpkg-respect-use=y --oneshot x11-libs/libXext x11-libs/libXtst
emerge --getbinpkgonly --binpkg-respect-use=n --oneshot dev-qt/qtwebengine dev-build/cmake dev-build/ninja
ebuild /overlay/www-client/reddit-linux/reddit-linux-0.1.1.ebuild clean fetch unpack prepare configure compile test install package merge
reddit-linux --test
QT_QPA_PLATFORM=offscreen reddit-linux --offline-test
find /var/cache/binpkgs/www-client -name '*.gpkg.tar' -exec cp {} /out/ \;
