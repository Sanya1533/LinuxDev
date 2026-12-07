Name:           maze
Version:        1.0
Release:        alt1
Summary:        Random maze generator
License:        MIT
Group:          Games/Other
URL:            https://uneex.org/LecturesCMC/LinuxApplicationDevelopment2026/09_PatchDiff
Source:         %name-%version.tar.gz
Patch1:         0001-command-line-size.patch
Patch2:         0002-command-line-symbols.patch
Patch3:         0003-command-line-seed.patch

BuildRequires:  gcc make patch

%description
Maze generates a connected random maze using configurable symbols, size,
and random seed.

%prep
%setup
%patch1 -p1
%patch2 -p1
%patch3 -p1

%build
%make_build maze

%check
test "$(./maze 42 '.#' 6 | wc -l)" -eq 13

%install
install -D maze %buildroot%_bindir/maze

%files
%_bindir/maze
