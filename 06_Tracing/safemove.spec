Name:           safemove
Version:        1.0
Release:        alt1
Summary:        File moving utility with deletion protection
License:        MIT
Group:          File tools
URL:            https://uneex.org/LecturesCMC/LinuxApplicationDevelopment2026/06_Tracing
Source:         %name-%version.tar.gz

BuildRequires:  gcc make strace

%description
Safemove copies a file to a new location and removes the source only after
the output has been written and closed successfully.  The package also
contains an LD_PRELOAD library that protects specially named files.

%prep
%setup

%build
%make_build CFLAGS="%optflags -std=c11 -Wall -Wextra -Wpedantic -Werror"

%check
make test

%install
make install DESTDIR=%buildroot

%files
%_bindir/move
%_bindir/safemove
%_libdir/%name/libprotect.so
%doc README.md
