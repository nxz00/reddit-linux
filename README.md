# Reddit on Linux

Open Reddit directly in a desktop window without browser tabs or an address bar.
This unofficial C++ application loads https://www.reddit.com/ in Qt WebEngine.
It is independent of Reddit, Inc. No Wine, API key, extension or separate account required.

## Use

**Start without a network connection** using the launcher action **Read offline** or
`reddit-linux --offline`. This opens a native Qt reader without creating a web profile or loading Reddit.
Use Ctrl+F to filter saved titles. The reader works only with previously saved text.

Press **F1** for the menu. Alt+Left and Alt+Right navigate, Alt+Home opens Reddit and Ctrl+R reloads. Ctrl+Plus and Ctrl+Minus zoom, Ctrl+0 resets.
External HTTP(S) links can open in your default browser. Third-party sign-in popups may fail.

Select text you are allowed to keep and press **Ctrl+S**. Press **Ctrl+O** to read or delete
saved excerpts, including when a page fails to load. This stores the title, URL without
query or fragment, and selected text in plaintext under
`~/.local/share/reddit-linux/offline` by default. Keep private excerpts private.
Live feeds, media and account actions need internet. Nothing is automatically archived.

Qt stores a separate browser profile with cookies and site data. Reddit receives your
web requests. The window uses the site favicon after loading. The generic launcher uses
a browser icon. Reddit trademarks and site content are not included in the MIT license.

## Build and install

Use CMake 3.20+, a C++17 compiler and Qt 6.4+ with WebEngine Widgets.
On Arch install `base-devel cmake qt6-webengine`. On Debian 13 install
`build-essential cmake qt6-base-dev qt6-webengine-dev`.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
ctest --test-dir build --output-on-failure
cmake --install build --prefix "$HOME/.local"
"$HOME/.local/bin/reddit-linux"
```

Ensure ~/.local/bin is on your desktop session PATH. For a live network test run
`build/reddit-linux --smoke-test` in a graphical session. This checks page text,
not authentication. Keep the system WebEngine updated.

## Packages

- [Release downloads](https://github.com/nxz00/reddit-linux/releases) include package checksums when published.
- Arch users can review `packaging/arch/PKGBUILD` and run `makepkg -si` in that directory. Use a path without spaces. This builds the latest main branch.
- Debian users can run `(cd build && cpack -G DEB)` on Debian or check [CI artifacts](https://github.com/nxz00/reddit-linux/actions/workflows/debian.yml).
- [Void Linux and Gentoo installation guide](packaging/README.md) with instructions for native packages, the XBPS template and the Portage overlay.

No distribution listing or upstream endorsement is implied. Report issues with your distribution,
Qt version and reproduction steps. Remove account data from logs and screenshots.
