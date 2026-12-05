Name:           rhasher
Version:        1.0
Release:        alt1
Summary:        Interactive frontend for librhash
License:        MIT
Group:          File tools
URL:            https://uneex.org/LecturesCMC/LinuxApplicationDevelopment2026/07_Environmental
Source:         %name-%version.tar.gz

BuildRequires:  gcc make librhash-devel libreadline-devel

%description
Rhasher is a simple REPL that calculates MD5, SHA1, and TTH hashes for
files and strings and prints them in hexadecimal or Base64 form.

%prep
%setup

%build
%configure
%make_build

%check
make check

%install
%makeinstall_std

%files
%_bindir/rhasher
