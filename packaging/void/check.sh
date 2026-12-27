#!/bin/sh
set -eux
# Use Void's disposable-container build style only inside this Docker job.
test -f /.dockerenv
test -d /out
mkdir -p /etc/xbps.d
cp /usr/share/xbps.d/*-repository-*.conf /etc/xbps.d/
sed -i "s/repo-default/repo-ci/g" /etc/xbps.d/*-repository-*.conf
xbps-install -Syu xbps
xbps-install -yu
xbps-install -y base-devel bash git curl grep xtools file bsdtar gawk findutils diffutils util-linux which
git clone --depth=1 https://github.com/void-linux/void-packages /repo
cd /repo
common/travis/set_mirror.sh
install -Dm644 /input/template srcpkgs/reddit-linux/template
xlint srcpkgs/reddit-linux/template
export XBPS_CHROOT_CMD=ethereal XBPS_ALLOW_CHROOT_BREAKOUT=yes
ln -s / masterdir
xbps-uhelper arch > /.xbps_chroot_init
./xbps-src -j2 -Q pkg reddit-linux
xbps-install -y --repository="$PWD/hostdir/binpkgs" reddit-linux
reddit-linux --test
QT_QPA_PLATFORM=offscreen reddit-linux --offline-test
cp hostdir/binpkgs/reddit-linux-0.1.1_1.x86_64.xbps /out/
