# Installing 0.1.1

Use the [release downloads](https://github.com/nxz00/reddit-linux/releases/tag/v0.1.1). Download SHA256SUMS and the desired package into a fresh directory, then run `sha256sum --check --ignore-missing SHA256SUMS`. Check for an OK line for each downloaded asset. Checksums help detect corruption. These packages are unsigned. Inspect the sources and use your distribution's normal trust policy.

## Arch and Debian

On Arch x86_64 use `sudo pacman -U ./reddit-linux-0.1.1-1-x86_64.pkg.tar.zst`. On Debian 13 amd64 use `sudo apt install ./reddit-linux_0.1.1_amd64.deb`. Avoid parallel installations in ~/.local and /usr because the desktop environment may prefer the old launcher.

## Void Linux

For x86_64 glibc, create a local repository in a clean download directory containing the verified XBPS package.

```sh
xbps-rindex -a reddit-linux-0.1.1_1.x86_64.xbps
sudo xbps-install --repository="$PWD" reddit-linux
```

To build from source instead, copy `packaging/void/template` to `srcpkgs/reddit-linux/template` in a current [void-packages](https://github.com/void-linux/void-packages) checkout. Use the normal unprivileged `./xbps-src binary-bootstrap` followed by `./xbps-src -Q pkg reddit-linux`. Install from `$PWD/hostdir/binpkgs` as above.

## Gentoo

Extract the verified overlay archive into a new directory at /var/db/repos/reddit-linux. The directory should contain metadata, profiles and www-client. Register it with a new /etc/portage/repos.conf/reddit-linux.conf file containing

```ini
[reddit-linux]
location = /var/db/repos/reddit-linux
auto-sync = no
```

Allow the testing keyword for this package only with `www-client/reddit-linux ~amd64` in package.accept_keywords. Review dependencies with `emerge -pv www-client/reddit-linux::reddit-linux`, then install with `emerge -av www-client/reddit-linux::reddit-linux`. The overlay is a static snapshot. Update it manually for future releases. Prefer rebuilding from source on Gentoo to match your local ABI and USE flags.

## Native checks

- [Arch x86_64](https://github.com/nxz00/reddit-linux/actions/runs/52181692681/job/161360442595) built and passed CTest.
- [Debian 13 amd64](https://github.com/nxz00/reddit-linux/actions/runs/52181056604) built, passed CTest and installed the DEB.
- [Void x86_64 glibc](https://github.com/nxz00/reddit-linux/actions/runs/52182321190) passed xlint, built with xbps-src, installed through XBPS and passed both installed tests.
- [Gentoo amd64](https://github.com/nxz00/reddit-linux/actions/runs/52182714290) built the ebuild, ran CTest, created a GPKG and passed both installed tests after a source merge.

## Verification

Run `reddit-linux --test` and `QT_QPA_PLATFORM=offscreen reddit-linux --offline-test`. Run `reddit-linux --offline` to open the reader. Both check.sh files are disposable CI container scripts and should never be run on your host.
