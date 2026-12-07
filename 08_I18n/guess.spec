Name:           guess
Version:        1.0
Release:        alt1
Summary:        Number guessing game
License:        MIT
Group:          Games/Other
URL:            https://uneex.org/LecturesCMC/LinuxApplicationDevelopment2026/08_I18n
Source:         %name-%version.tar.gz

BuildRequires:  gcc make gettext gettext-tools

%description
Guess determines a number from 1 to 100 by asking translated yes-or-no
questions and using binary search.

%prep
%setup

%build
%configure
%make_build

%check
make check

%install
%makeinstall_std
%find_lang %name

%files -f %name.lang
%_bindir/guess
