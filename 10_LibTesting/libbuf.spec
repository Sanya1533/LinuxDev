Name:           libbuf
Version:        1.0
Release:        alt1
Summary:        Growable memory buffers for C99
License:        Unlicense
Group:          System/Libraries
URL:            https://github.com/skeeto/growable-buf
Source:         %name-%version.tar.gz

BuildRequires:  gcc make pkg-config libcheck-devel

%description
Libbuf implements type-safe growable memory buffers using C99 macros.

%package devel
Summary:        Development files for libbuf
Group:          Development/C
Requires:       %name = %EVR

%description devel
Header and linker files for developing applications with libbuf.

%prep
%setup

%build
%configure --disable-static
%make_build

%check
make check

%install
%makeinstall_std
rm -f %buildroot%_libdir/libbuf.la

%files
%doc UNLICENSE
%_libdir/libbuf.so.1*

%files devel
%_includedir/buf.h
%_libdir/libbuf.so
