Name:           range
Version:        1.0
Release:        alt1
Summary:        Arithmetic progression generator
License:        MIT
Group:          Other
URL:            https://uneex.org/LecturesCMC/LinuxApplicationDevelopment2026/05_Debugging
Source:         %name-%version.tar.gz

BuildRequires:  gcc gdb make

%description
Range prints an arithmetic progression using one to three command-line
arguments in the same form as the Python range function.

%prep
%setup

%build
make

%check
make test

%install
make install DESTDIR=%buildroot

%files
%_bindir/range