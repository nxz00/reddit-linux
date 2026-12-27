EAPI=8
inherit cmake

DESCRIPTION="Unofficial Reddit desktop window with an offline reading list"
HOMEPAGE="https://github.com/nxz00/reddit-linux"
COMMIT=0c14f71e46b4565eaf309b0f4bf8c837ef517c7e
SRC_URI="https://codeload.github.com/nxz00/reddit-linux/tar.gz/${COMMIT} -> ${P}.tar.gz"
S="${WORKDIR}/${PN}-${COMMIT}"
LICENSE="MIT"
SLOT="0"
KEYWORDS="~amd64"
RDEPEND="dev-qt/qtbase:6[gui,widgets]
	dev-qt/qtwebengine:6[widgets]"
DEPEND="${RDEPEND}"
