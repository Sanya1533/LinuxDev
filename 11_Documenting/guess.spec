Name:           guess
Version:        2.0
Release:        alt1
Summary:        Documented number guessing game
License:        MIT
Group:          Games/Other
URL:            https://uneex.org/LecturesCMC/LinuxApplicationDevelopment2026/11_Documenting
Source:         %name-%version.tar.gz

BuildRequires:  gcc make gettext gettext-tools doxygen help2man

%description
Guess determines an Arabic or Roman number from 1 to 100 using binary search.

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
%_man1dir/guess.1*
%_docdir/%name/html
