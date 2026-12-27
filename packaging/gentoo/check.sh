#!/bin/bash
set -euxo pipefail
mkdir -p /etc/portage/repos.conf
printf '[reddit-linux]\nlocation = /overlay\nauto-sync = no\n' > /etc/portage/repos.conf/reddit-linux.conf
eselect profile set default/linux/amd64/23.0/desktop
export MAKEOPTS=-j2
deps=(dev-qt/qtwebengine dev-build/cmake dev-build/ninja)
# Resolve the complete desktop set with one ABI. Keep any source fallback bounded.
if emerge -pgK --binpkg-respect-use=y --oneshot "${deps[@]}"; then
    emerge -gK --binpkg-respect-use=y --oneshot "${deps[@]}"
else
    emerge -pg --binpkg-respect-use=y --oneshot "${deps[@]}" | tee /tmp/plan
    if grep -E '^\[ebuild.*dev-qt/(qtwebengine|qtbase|qtdeclarative)' /tmp/plan; then
        echo 'A matching Qt binary is required on CI.'
        exit 1
    fi
    emerge -g --binpkg-respect-use=y --oneshot "${deps[@]}"
fi
ebuild /overlay/www-client/reddit-linux/reddit-linux-0.1.1.ebuild clean fetch unpack prepare configure compile test install package merge
reddit-linux --test
QT_QPA_PLATFORM=offscreen reddit-linux --offline-test
find /var/cache/binpkgs/www-client -name '*.gpkg.tar' -exec cp {} /out/ \;
