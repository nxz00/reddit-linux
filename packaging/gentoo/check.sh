#!/bin/bash
set -euxo pipefail
mkdir -p /etc/portage/repos.conf
printf '[reddit-linux]\nlocation = /overlay\nauto-sync = no\n' > /etc/portage/repos.conf/reddit-linux.conf
eselect profile set default/linux/amd64/23.0/desktop
export MAKEOPTS=-j2
mkdir -p /etc/portage/package.use
cat > /etc/portage/package.use/qt-ci <<EOF
sys-libs/zlib minizip
dev-libs/libxml2 icu
dev-qt/qtwebchannel qml
dev-qt/qtwebengine -accessibility alsa bindist -custom-cflags -designer -geolocation jumbo-build -kerberos opengl pdfium -pulseaudio qml -screencast system-icu -test -vaapi vulkan -webdriver widgets
dev-qt/qtbase X -accessibility -brotli concurrent cups -custom-cflags dbus -eglfs -evdev -gles2-only -gssapi gtk gui icu -io-uring -journald libinput libproxy -mysql network nls -oci8 -odbc opengl -postgres -renderdoc -sctp sql sqlite ssl -syslog -test -tslib udev vulkan wayland widgets xml zstd
dev-qt/qtdeclarative -accessibility -custom-cflags jit network opengl -qmlls sql ssl svg vulkan wayland widgets
EOF
emerge -gK --oneshot --binpkg-respect-use=y "sys-libs/zlib[minizip]"
deps=(dev-qt/qtwebengine dev-build/cmake dev-build/ninja)
# Resolve the complete desktop set with one ABI. Keep any source fallback bounded.
if emerge -pgK --binpkg-respect-use=y --oneshot "${deps[@]}"; then
    emerge -gK --binpkg-respect-use=y --oneshot "${deps[@]}"
else
    emerge --color=n -pg --binpkg-respect-use=y --oneshot "${deps[@]}" | tee /tmp/plan
    if grep -E '^\[ebuild.*dev-qt/(qtwebengine|qtbase|qtdeclarative)' /tmp/plan; then
        echo 'A matching Qt binary is required on CI.'
        exit 1
    fi
    emerge --jobs=3 -g --binpkg-respect-use=y --oneshot "${deps[@]}"
fi
ebuild /overlay/www-client/reddit-linux/reddit-linux-0.1.1.ebuild clean fetch unpack prepare configure compile test install package merge
reddit-linux --test
QT_QPA_PLATFORM=offscreen reddit-linux --offline-test
find /var/cache/binpkgs/www-client -name '*.gpkg.tar' -exec cp {} /out/ \;
