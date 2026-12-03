Name:           show
Version:        1.0
Release:        alt1
Summary:        Simple ncurses file viewer
License:        MIT
Group:          Other
URL:            https://uneex.org/LecturesCMC/LinuxApplicationDevelopment2026/03_Packaging
Source:         %name-%version.tar.gz

BuildRequires:  libncursesw-devel

%description
Show displays a text file one screen at a time and scrolls it one line
when the space key is pressed.

%prep
%setup

%build
%make_build CFLAGS="%optflags -std=c11 -Wall -Wextra -Wpedantic -Werror"

%install
make install DESTDIR=%buildroot

%files
%_bindir/Show

