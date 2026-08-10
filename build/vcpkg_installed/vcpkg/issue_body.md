Package: icu[core,tools]:x64-windows@78.3

**Host Environment**

- Host: x64-windows
- Compiler: MSVC 19.51.36243.0
- CMake Version: 4.3.2
-    vcpkg-tool version: 2026-04-08-e0612b42ce44e55a0e630f2ee9d3c533a63d8bc1
    vcpkg-scripts version: f7f94113 2026-05-20 (11 hours ago)

**To Reproduce**

`vcpkg install `

**Failure logs**

```
Downloading https://github.com/unicode-org/icu/releases/download/release-78.3/icu4c-78.3-sources.tgz -> icu4c-78.3-sources.tgz
Successfully downloaded icu4c-78.3-sources.tgz
-- Extracting source C:/vcpkg/downloads/icu4c-78.3-sources.tgz
-- Applying patch disable-static-prefix.patch
-- Applying patch fix_bsd_and_solaris.patch
-- Applying patch fix_parallel_build_on_windows.patch
-- Applying patch mh-darwin.patch
-- Applying patch mh-mingw.patch
-- Applying patch mh-msys-msvc.patch
-- Applying patch subdirs.patch
-- Applying patch vcpkg-cross-data.patch
-- Using source at C:/vcpkg/buildtrees/icu/src/icu4c-78-cf37c79c4c.clean
-- Getting CMake variables for x64-windows
-- Loading CMake variables from C:/vcpkg/buildtrees/icu/cmake-get-vars_C_CXX-x64-windows.cmake.log
Downloading msys2-autoconf-wrapper-20250528-1-any.pkg.tar.zst, trying https://mirror.msys2.org/msys/x86_64/autoconf-wrapper-20250528-1-any.pkg.tar.zst
Successfully downloaded msys2-autoconf-wrapper-20250528-1-any.pkg.tar.zst
Downloading msys2-automake-wrapper-20250528-1-any.pkg.tar.zst, trying https://mirror.msys2.org/msys/x86_64/automake-wrapper-20250528-1-any.pkg.tar.zst
Successfully downloaded msys2-automake-wrapper-20250528-1-any.pkg.tar.zst
Downloading msys2-autoconf-archive-2024.10.16-1-any.pkg.tar.zst, trying https://mirror.msys2.org/msys/x86_64/autoconf-archive-2024.10.16-1-any.pkg.tar.zst
Successfully downloaded msys2-autoconf-archive-2024.10.16-1-any.pkg.tar.zst
Downloading msys2-binutils-2.45.1-1-x86_64.pkg.tar.zst, trying https://mirror.msys2.org/msys/x86_64/binutils-2.45.1-1-x86_64.pkg.tar.zst
Successfully downloaded msys2-binutils-2.45.1-1-x86_64.pkg.tar.zst
Downloading msys2-libtool-2.5.4-4-x86_64.pkg.tar.zst, trying https://mirror.msys2.org/msys/x86_64/libtool-2.5.4-4-x86_64.pkg.tar.zst
Successfully downloaded msys2-libtool-2.5.4-4-x86_64.pkg.tar.zst
Downloading msys2-make-4.4.1-2-x86_64.pkg.tar.zst, trying https://mirror.msys2.org/msys/x86_64/make-4.4.1-2-x86_64.pkg.tar.zst
Successfully downloaded msys2-make-4.4.1-2-x86_64.pkg.tar.zst
Downloading msys2-which-2.23-4-x86_64.pkg.tar.zst, trying https://mirror.msys2.org/msys/x86_64/which-2.23-4-x86_64.pkg.tar.zst
Successfully downloaded msys2-which-2.23-4-x86_64.pkg.tar.zst
Downloading msys2-bash-5.3.009-1-x86_64.pkg.tar.zst, trying https://mirror.msys2.org/msys/x86_64/bash-5.3.009-1-x86_64.pkg.tar.zst
Successfully downloaded msys2-bash-5.3.009-1-x86_64.pkg.tar.zst
Downloading msys2-coreutils-8.32-5-x86_64.pkg.tar.zst, trying https://mirror.msys2.org/msys/x86_64/coreutils-8.32-5-x86_64.pkg.tar.zst
Successfully downloaded msys2-coreutils-8.32-5-x86_64.pkg.tar.zst
Downloading msys2-file-5.46-2-x86_64.pkg.tar.zst, trying https://mirror.msys2.org/msys/x86_64/file-5.46-2-x86_64.pkg.tar.zst
Successfully downloaded msys2-file-5.46-2-x86_64.pkg.tar.zst
Downloading msys2-gawk-5.3.2-1-x86_64.pkg.tar.zst, trying https://mirror.msys2.org/msys/x86_64/gawk-5.3.2-1-x86_64.pkg.tar.zst
Successfully downloaded msys2-gawk-5.3.2-1-x86_64.pkg.tar.zst
Downloading msys2-grep-1~3.0-7-x86_64.pkg.tar.zst, trying https://mirror.msys2.org/msys/x86_64/grep-1~3.0-7-x86_64.pkg.tar.zst
Successfully downloaded msys2-grep-1~3.0-7-x86_64.pkg.tar.zst
Downloading msys2-gzip-1.14-1-x86_64.pkg.tar.zst, trying https://mirror.msys2.org/msys/x86_64/gzip-1.14-1-x86_64.pkg.tar.zst
Successfully downloaded msys2-gzip-1.14-1-x86_64.pkg.tar.zst
Downloading msys2-diffutils-3.12-1-x86_64.pkg.tar.zst, trying https://mirror.msys2.org/msys/x86_64/diffutils-3.12-1-x86_64.pkg.tar.zst
Successfully downloaded msys2-diffutils-3.12-1-x86_64.pkg.tar.zst
Downloading msys2-pkgconf-2.5.1-1-x86_64.pkg.tar.zst, trying https://mirror.msys2.org/msys/x86_64/pkgconf-2.5.1-1-x86_64.pkg.tar.zst
Successfully downloaded msys2-pkgconf-2.5.1-1-x86_64.pkg.tar.zst
Downloading msys2-sed-4.9-1-x86_64.pkg.tar.zst, trying https://mirror.msys2.org/msys/x86_64/sed-4.9-1-x86_64.pkg.tar.zst
Successfully downloaded msys2-sed-4.9-1-x86_64.pkg.tar.zst
-- Using cached msys2-msys2-runtime-3.6.5-1-x86_64.pkg.tar.zst
Downloading msys2-autoconf2.72-2.72-3-any.pkg.tar.zst, trying https://mirror.msys2.org/msys/x86_64/autoconf2.72-2.72-3-any.pkg.tar.zst
Successfully downloaded msys2-autoconf2.72-2.72-3-any.pkg.tar.zst
Downloading msys2-automake1.16-1.16.5-1-any.pkg.tar.zst, trying https://mirror.msys2.org/msys/x86_64/automake1.16-1.16.5-1-any.pkg.tar.zst
Successfully downloaded msys2-automake1.16-1.16.5-1-any.pkg.tar.zst
Downloading msys2-automake1.17-1.17-1-any.pkg.tar.zst, trying https://mirror.msys2.org/msys/x86_64/automake1.17-1.17-1-any.pkg.tar.zst
Successfully downloaded msys2-automake1.17-1.17-1-any.pkg.tar.zst
Downloading msys2-automake1.18-1.18.1-1-any.pkg.tar.zst, trying https://mirror.msys2.org/msys/x86_64/automake1.18-1.18.1-1-any.pkg.tar.zst
Successfully downloaded msys2-automake1.18-1.18.1-1-any.pkg.tar.zst
Downloading msys2-libiconv-1.18-1-x86_64.pkg.tar.zst, trying https://mirror.msys2.org/msys/x86_64/libiconv-1.18-1-x86_64.pkg.tar.zst
Successfully downloaded msys2-libiconv-1.18-1-x86_64.pkg.tar.zst
Downloading msys2-libintl-0.22.5-1-x86_64.pkg.tar.zst, trying https://mirror.msys2.org/msys/x86_64/libintl-0.22.5-1-x86_64.pkg.tar.zst
Successfully downloaded msys2-libintl-0.22.5-1-x86_64.pkg.tar.zst
Downloading msys2-zlib-1.3.1-1-x86_64.pkg.tar.zst, trying https://mirror.msys2.org/msys/x86_64/zlib-1.3.1-1-x86_64.pkg.tar.zst
Successfully downloaded msys2-zlib-1.3.1-1-x86_64.pkg.tar.zst
Downloading msys2-findutils-4.10.0-2-x86_64.pkg.tar.zst, trying https://mirror.msys2.org/msys/x86_64/findutils-4.10.0-2-x86_64.pkg.tar.zst
Successfully downloaded msys2-findutils-4.10.0-2-x86_64.pkg.tar.zst
Downloading msys2-tar-1.35-3-x86_64.pkg.tar.zst, trying https://mirror.msys2.org/msys/x86_64/tar-1.35-3-x86_64.pkg.tar.zst
Successfully downloaded msys2-tar-1.35-3-x86_64.pkg.tar.zst
Downloading msys2-gmp-6.3.0-2-x86_64.pkg.tar.zst, trying https://mirror.msys2.org/msys/x86_64/gmp-6.3.0-2-x86_64.pkg.tar.zst
Successfully downloaded msys2-gmp-6.3.0-2-x86_64.pkg.tar.zst
Downloading msys2-gcc-libs-15.2.0-1-x86_64.pkg.tar.zst, trying https://mirror.msys2.org/msys/x86_64/gcc-libs-15.2.0-1-x86_64.pkg.tar.zst
Successfully downloaded msys2-gcc-libs-15.2.0-1-x86_64.pkg.tar.zst
Downloading msys2-libbz2-1.0.8-4-x86_64.pkg.tar.zst, trying https://mirror.msys2.org/msys/x86_64/libbz2-1.0.8-4-x86_64.pkg.tar.zst
Successfully downloaded msys2-libbz2-1.0.8-4-x86_64.pkg.tar.zst
Downloading msys2-liblzma-5.8.2-1-x86_64.pkg.tar.zst, trying https://mirror.msys2.org/msys/x86_64/liblzma-5.8.2-1-x86_64.pkg.tar.zst
Successfully downloaded msys2-liblzma-5.8.2-1-x86_64.pkg.tar.zst
Downloading msys2-libzstd-1.5.7-1-x86_64.pkg.tar.zst, trying https://mirror.msys2.org/msys/x86_64/libzstd-1.5.7-1-x86_64.pkg.tar.zst
Successfully downloaded msys2-libzstd-1.5.7-1-x86_64.pkg.tar.zst
Downloading msys2-libreadline-8.3.003-1-x86_64.pkg.tar.zst, trying https://mirror.msys2.org/msys/x86_64/libreadline-8.3.003-1-x86_64.pkg.tar.zst
Successfully downloaded msys2-libreadline-8.3.003-1-x86_64.pkg.tar.zst
Downloading msys2-mpfr-4.2.2-1-x86_64.pkg.tar.zst, trying https://mirror.msys2.org/msys/x86_64/mpfr-4.2.2-1-x86_64.pkg.tar.zst
Successfully downloaded msys2-mpfr-4.2.2-1-x86_64.pkg.tar.zst
Downloading msys2-libpcre-8.45-5-x86_64.pkg.tar.zst, trying https://mirror.msys2.org/msys/x86_64/libpcre-8.45-5-x86_64.pkg.tar.zst
Successfully downloaded msys2-libpcre-8.45-5-x86_64.pkg.tar.zst
Downloading msys2-m4-1.4.19-2-x86_64.pkg.tar.zst, trying https://mirror.msys2.org/msys/x86_64/m4-1.4.19-2-x86_64.pkg.tar.zst
Successfully downloaded msys2-m4-1.4.19-2-x86_64.pkg.tar.zst
Downloading msys2-perl-5.40.3-1-x86_64.pkg.tar.zst, trying https://mirror.msys2.org/msys/x86_64/perl-5.40.3-1-x86_64.pkg.tar.zst
Successfully downloaded msys2-perl-5.40.3-1-x86_64.pkg.tar.zst
Downloading msys2-ncurses-6.5.20240831-2-x86_64.pkg.tar.zst, trying https://mirror.msys2.org/msys/x86_64/ncurses-6.5.20240831-2-x86_64.pkg.tar.zst
Successfully downloaded msys2-ncurses-6.5.20240831-2-x86_64.pkg.tar.zst
Downloading msys2-libxcrypt-4.5.2-1-x86_64.pkg.tar.zst, trying https://mirror.msys2.org/msys/x86_64/libxcrypt-4.5.2-1-x86_64.pkg.tar.zst
Successfully downloaded msys2-libxcrypt-4.5.2-1-x86_64.pkg.tar.zst
-- Applying patch C:/vcpkg/scripts/cmake/compile_wrapper_consider_clang-cl.patch
-- Using msys root at C:/vcpkg/downloads/tools/msys2/19f68f647e350a23
-- Using cached msys2-mingw-w64-x86_64-pkgconf-1~2.5.1-1-any.pkg.tar.zst
-- Using cached msys2-msys2-runtime-3.6.5-1-x86_64.pkg.tar.zst
-- Using msys root at C:/vcpkg/downloads/tools/msys2/3e71d1f8e22ab23f
-- Configuring x64-windows-dbg
-- Configuring x64-windows-rel
-- Using cached msys2-autoconf-wrapper-20250528-1-any.pkg.tar.zst
-- Using cached msys2-automake-wrapper-20250528-1-any.pkg.tar.zst
-- Using cached msys2-autoconf-archive-2024.10.16-1-any.pkg.tar.zst
-- Using cached msys2-binutils-2.45.1-1-x86_64.pkg.tar.zst
-- Using cached msys2-libtool-2.5.4-4-x86_64.pkg.tar.zst
-- Using cached msys2-make-4.4.1-2-x86_64.pkg.tar.zst
-- Using cached msys2-which-2.23-4-x86_64.pkg.tar.zst
-- Using cached msys2-bash-5.3.009-1-x86_64.pkg.tar.zst
-- Using cached msys2-coreutils-8.32-5-x86_64.pkg.tar.zst
-- Using cached msys2-file-5.46-2-x86_64.pkg.tar.zst
-- Using cached msys2-gawk-5.3.2-1-x86_64.pkg.tar.zst
-- Using cached msys2-grep-1~3.0-7-x86_64.pkg.tar.zst
-- Using cached msys2-gzip-1.14-1-x86_64.pkg.tar.zst
-- Using cached msys2-diffutils-3.12-1-x86_64.pkg.tar.zst
-- Using cached msys2-pkgconf-2.5.1-1-x86_64.pkg.tar.zst
-- Using cached msys2-sed-4.9-1-x86_64.pkg.tar.zst
-- Using cached msys2-msys2-runtime-3.6.5-1-x86_64.pkg.tar.zst
-- Using cached msys2-autoconf2.72-2.72-3-any.pkg.tar.zst
-- Using cached msys2-automake1.16-1.16.5-1-any.pkg.tar.zst
-- Using cached msys2-automake1.17-1.17-1-any.pkg.tar.zst
-- Using cached msys2-automake1.18-1.18.1-1-any.pkg.tar.zst
-- Using cached msys2-libiconv-1.18-1-x86_64.pkg.tar.zst
-- Using cached msys2-libintl-0.22.5-1-x86_64.pkg.tar.zst
-- Using cached msys2-zlib-1.3.1-1-x86_64.pkg.tar.zst
-- Using cached msys2-findutils-4.10.0-2-x86_64.pkg.tar.zst
-- Using cached msys2-tar-1.35-3-x86_64.pkg.tar.zst
-- Using cached msys2-gmp-6.3.0-2-x86_64.pkg.tar.zst
-- Using cached msys2-gcc-libs-15.2.0-1-x86_64.pkg.tar.zst
-- Using cached msys2-libbz2-1.0.8-4-x86_64.pkg.tar.zst
-- Using cached msys2-liblzma-5.8.2-1-x86_64.pkg.tar.zst
-- Using cached msys2-libzstd-1.5.7-1-x86_64.pkg.tar.zst
-- Using cached msys2-libreadline-8.3.003-1-x86_64.pkg.tar.zst
-- Using cached msys2-mpfr-4.2.2-1-x86_64.pkg.tar.zst
-- Using cached msys2-libpcre-8.45-5-x86_64.pkg.tar.zst
-- Using cached msys2-m4-1.4.19-2-x86_64.pkg.tar.zst
-- Using cached msys2-perl-5.40.3-1-x86_64.pkg.tar.zst
-- Using cached msys2-ncurses-6.5.20240831-2-x86_64.pkg.tar.zst
-- Using cached msys2-libxcrypt-4.5.2-1-x86_64.pkg.tar.zst
-- Using msys root at C:/vcpkg/downloads/tools/msys2/19f68f647e350a23
-- Building/Installing x64-windows-dbg
-- Making target 'all' for x64-windows-dbg
-- Making target 'install' for x64-windows-dbg
-- Building/Installing x64-windows-rel
-- Making target 'all' for x64-windows-rel
CMake Error at scripts/cmake/vcpkg_execute_build_process.cmake:134 (message):
    Command failed: C:/vcpkg/downloads/tools/msys2/19f68f647e350a23/usr/bin/bash.exe --noprofile --norc --debug -c "CPP='compile cl.exe -E' CC='compile cl.exe' CXX='compile cl.exe' CC_FOR_BUILD='compile cl.exe' CPP_FOR_BUILD='compile cl.exe -E' CXX_FOR_BUILD='compile cl.exe' RC='windres-rc rc.exe' WINDRES='windres-rc rc.exe' AR='ar-lib lib.exe' LD='link.exe -verbose' RANLIB=':' STRIP=': STRIP-disabled' NM='dumpbin.exe -symbols -headers' DLLTOOL='link.exe -verbose -dll' CCAS=': CCAS-disabled' AS=': AS-disabled' C:/vcpkg/downloads/tools/msys2/19f68f647e350a23/usr/bin/make.exe V=1 -j 5 --trace -f Makefile all DESTDIR=/C/vcpkg/packages/icu_x64-windows"
    Working Directory: C:/vcpkg/buildtrees/icu/x64-windows-rel
    See logs for more information:
      C:\vcpkg\buildtrees\icu\make-all-x64-windows-rel-out.log
      C:\vcpkg\buildtrees\icu\make-all-x64-windows-rel-err.log

Call Stack (most recent call first):
  D:/scrapper/build/vcpkg_installed/x64-windows/share/vcpkg-make/vcpkg_make.cmake:68 (vcpkg_execute_build_process)
  D:/scrapper/build/vcpkg_installed/x64-windows/share/vcpkg-make/vcpkg_make_install.cmake:110 (vcpkg_run_shell_as_build)
  ports/icu/portfile.cmake:76 (vcpkg_make_install)
  scripts/ports.cmake:206 (include)



```

<details><summary>C:\vcpkg\buildtrees\icu\make-all-x64-windows-rel-err.log</summary>

```
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
...
Skipped 6567 lines
...
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'cl : Command line warning D9002 : 
ignoring unknown option '-Xcompiler'cl : Command line warning D9002 : 
ignoring unknown option '-Xcompiler'cl : Command line warning D9002 : 
ignoring unknown option '-Xcompiler'cl : Command line warning D9002 : 
ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'ignoring unknown option '-Xcompiler'

cl : Command line warning D9002 : cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'ignoring unknown option '-Xcompiler'

cl : Command line warning D9002 : cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'ignoring unknown option '-Xcompiler'

cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
cl : Command line warning D9002 : ignoring unknown option '-Xcompiler'
bash: line 1: compile: command not found
-- return status = 127
Failed to compile oma.c
make[2]: compile: No such file or directory
make[2]: *** [../.././../src/icu4c-78-cf37c79c4c.clean/source/config/mh-msys-msvc:140: uconv.o] Error 127
make[2]: *** Waiting for unfinished jobs....
make[2]: compile: No such file or directory
make[2]: *** [../.././../src/icu4c-78-cf37c79c4c.clean/source/config/mh-msys-msvc:135: uwmsg.o] Error 127
make[1]: *** [Makefile:49: all-recursive] Error 2
make: *** [Makefile:153: all-recursive] Error 2
```
</details>

<details><summary>C:\vcpkg\buildtrees\icu\make-all-x64-windows-rel-out.log</summary>

```
Makefile:254: update target 'config/icucross.mk' due to: target does not exist
echo rebuilding config/icucross.mk
Makefile:265: update target 'config/icucross.inc' due to: target does not exist
echo rebuilding config/icucross.inc
Makefile:347: update target 'config/pkgdata.inc' due to: target does not exist
cd ./config; \
	C:/vcpkg/downloads/tools/msys2/19f68f647e350a23/usr/bin/make -f pkgdataMakefile
rebuilding config/icucross.mk
(echo "CROSS_ICU_VERSION=78.3" ;\
  echo "TOOLEXEEXT=.exe" \
   ) > config/icucross.mk
rebuilding config/icucross.inc
(grep '^CURR_FULL_DIR' ./icudefs.mk ; \
  grep '^CURR_FULL_DIR' ./../src/icu4c-78-cf37c79c4c.clean/source/config/mh-msys-msvc || echo ""; \
   ) > config/icucross.inc
Makefile:355: update target 'config/icu-config' due to: target does not exist
rm -rf config/icu-config
Makefile:275: update target 'config/icu-uc.pc' due to: target does not exist
cat config/icu.pc > config/icu-uc.pc
make[1]: Entering directory '/c/vcpkg/buildtrees/icu/x64-windows-rel/config'
pkgdataMakefile:41: update target 'clean' due to: target does not exist
rm -rf pkgdata.inc
/usr/bin/install -c ./../src/icu4c-78-cf37c79c4c.clean/source/config/icu-config-top config/icu-config
(echo 'TOOLBINDIR=$(cross_buildroot)/bin' ;\
  echo 'TOOLLIBDIR=$(cross_buildroot)/lib' ;\
  echo "INVOKE=PATH="'$(TOOLLIBDIR):$(cross_buildroot)/stubdata:$(cross_buildroot)/tools/ctestfw:$$'"PATH" ;\
  echo "PKGDATA_INVOKE=PATH="'$(cross_buildroot)/stubdata:$(cross_buildroot)/tools/ctestfw:$(TOOLLIBDIR):$$'"PATH " ;\
  echo ) >> config/icucross.mk
pkgdataMakefile:22: update target 'all' due to: target does not exist
echo GENCCODE_ASSEMBLY_TYPE= >> pkgdata.inc
chmod u+w config/icu-config
echo "Description: "International Components for Unicode": Common and Data libraries" >> config/icu-uc.pc
echo SO=dll >> pkgdata.inc
echo "# Following from icu/icu4c/source/config/Makefile.inc" >> config/icu-config
Makefile:287: update target 'config/icu-i18n.pc' due to: target does not exist
cat config/icu.pc > config/icu-i18n.pc
Makefile:299: update target 'config/icu-io.pc' due to: target does not exist
cat config/icu.pc > config/icu-io.pc
echo "Name: icu-uc" >> config/icu-uc.pc
echo SOBJ=dll >> pkgdata.inc
LC_ALL=C /usr/bin/sed -f ./../src/icu4c-78-cf37c79c4c.clean/source/config/make2sh.sed < ./config/Makefile.inc | grep -v '#M#' | uniq >> config/icu-config
echo "Libs:" '-L${libdir}' "-licuuc" >> config/icu-uc.pc
echo A=lib >> pkgdata.inc
echo "Description: "International Components for Unicode": Stream and I/O Library" >> config/icu-io.pc
echo "Description: "International Components for Unicode": Internationalization library" >> config/icu-i18n.pc
echo "Name: icu-io" >> config/icu-io.pc
echo "Libs.private:" "-licudt" '${baselibs}' >> config/icu-uc.pc
echo LIBPREFIX= >> pkgdata.inc
echo "# Following from mh-msys-msvc" >> config/icu-config
echo "Requires.private: icu-i18n" >> config/icu-io.pc
echo LIB_EXT_ORDER=78.dll >> pkgdata.inc
echo config/icu-uc.pc updated.
LC_ALL=C /usr/bin/sed -f ./../src/icu4c-78-cf37c79c4c.clean/source/config/make2sh.sed < ./../src/icu4c-78-cf37c79c4c.clean/source/config/mh-msys-msvc | grep -v '#M#' | uniq >> config/icu-config
config/icu-uc.pc updated.
echo "Libs:" '-L${libdir}' "-licuio" >> config/icu-io.pc
echo COMPILE="compile cl.exe   -DHAVE_DLOPEN=0 -DU_HAVE_MMAP=0 -DU_HAVE_DIRENT_H=0 -DU_HAVE_POPEN=0 -DU_HAVE_TZNAME=0 -DU_HAVE_WCSCPY=0  -DU_RELEASE=1 -D_CRT_SECURE_NO_DEPRECATE -DU_ALL_IMPLEMENTATION -DU_ATTRIBUTE_DEPRECATED= -DWIN32 -DCYGWINMSVC -Xcompiler -nologo -Xcompiler -DWIN32 -Xcompiler -D_WINDOWS -Xcompiler -utf-8 -Xcompiler -MP -Xcompiler -MD -Xcompiler -O2 -Xcompiler -Oi -Xcompiler -Gy -Xcompiler -DNDEBUG -Xcompiler -Z7 -W4 -W4   -GF -nologo -utf-8 -c" >> pkgdata.inc
echo "Name: icu-i18n" >> config/icu-i18n.pc
Makefile:145: update target 'lib' due to: target does not exist
/bin/sh ./../src/icu4c-78-cf37c79c4c.clean/source/mkinstalldirs lib
echo config/icu-io.pc updated.
echo LIBFLAGS="-I/D/scrapper/build/vcpkg_installed/x64-windows/include  " >> pkgdata.inc
echo "Requires.private: icu-uc" >> config/icu-i18n.pc
config/icu-io.pc updated.
Makefile:145: update target 'bin' due to: target does not exist
/bin/sh ./../src/icu4c-78-cf37c79c4c.clean/source/mkinstalldirs bin
echo GENLIB="LINK.EXE -DLL -Xlinker -Xlinker -Xlinker -LIBPATH:D:/scrapper/build/vcpkg_installed/x64-windows/lib -Xlinker -Xlinker -Xlinker -machine:x64 -Xlinker -Xlinker -Xlinker -nologo -Xlinker -Xlinker -Xlinker -DEBUG -Xlinker -Xlinker -Xlinker -INCREMENTAL:NO -Xlinker -Xlinker -Xlinker -OPT:REF -Xlinker -Xlinker -Xlinker -OPT:ICF  -nologo" >> pkgdata.inc
echo "Libs:" '-L${libdir}' "-licuin" >> config/icu-i18n.pc
cat ./../src/icu4c-78-cf37c79c4c.clean/source/config/icu-config-bottom >> config/icu-config
mkdir lib
echo LDICUDTFLAGS=-NOENTRY >> pkgdata.inc
echo config/icu-i18n.pc updated.
config/icu-i18n.pc updated.
mkdir bin
chmod u-w config/icu-config
echo LD_SONAME=-IMPLIB: >> pkgdata.inc
Makefile:153: update target 'all-recursive' due to: target is .PHONY
dot_seen=no; \
target=`echo all-recursive | sed s/-recursive//`; \
list='stubdata common i18n  io tools data extra  '; for subdir in $list; do \
  echo "C:/vcpkg/downloads/tools/msys2/19f68f647e350a23/usr/bin/make[0]: Making \`$target' in \`$subdir'"; \
  if test "$subdir" = "."; then \
    dot_seen=yes; \
    local_target="$target-local"; \
  else \
    local_target="$target"; \
  fi; \
  (cd $subdir && C:/vcpkg/downloads/tools/msys2/19f68f647e350a23/usr/bin/make RECURSIVE=YES $local_target) || exit; \
done; \
if test "$dot_seen" = "no"; then \
  C:/vcpkg/downloads/tools/msys2/19f68f647e350a23/usr/bin/make "$target-local" || exit; \
fi
echo RPATH_FLAGS= >> pkgdata.inc
echo BIR_LDFLAGS= >> pkgdata.inc
C:/vcpkg/downloads/tools/msys2/19f68f647e350a23/usr/bin/make[0]: Making `all' in `stubdata'
make[1]: Entering directory '/c/vcpkg/buildtrees/icu/x64-windows-rel/stubdata'
echo AR=ar-lib lib.exe >> pkgdata.inc
echo ARFLAGS=-machine:x64 -nologo cr r >> pkgdata.inc
generating dependency information for .././../src/icu4c-78-cf37c79c4c.clean/source/stubdata/stubdata.cpp
echo RANLIB=ls -s >> pkgdata.inc
echo INSTALL_CMD=/usr/bin/install -c >> pkgdata.inc
make[1]: Leaving directory '/c/vcpkg/buildtrees/icu/x64-windows-rel/config'
Makefile:174: update target 'all-local' due to: target is .PHONY
echo "Note: rebuild with \"C:/vcpkg/downloads/tools/msys2/19f68f647e350a23/usr/bin/make VERBOSE=1 all\" to show all compiler parameters."
.././../src/icu4c-78-cf37c79c4c.clean/source/config/mh-msys-msvc:140: update target 'stubdata.o' due to: target does not exist
compile cl.exe   -DHAVE_DLOPEN=0 -DU_HAVE_MMAP=0 -DU_HAVE_DIRENT_H=0 -DU_HAVE_POPEN=0 -DU_HAVE_TZNAME=0 -DU_HAVE_WCSCPY=0  -DU_RELEASE=1 -D_CRT_SECURE_NO_DEPRECATE -I.././../src/icu4c-78-cf37c79c4c.clean/source/common  -DU_ALL_IMPLEMENTATION -DU_ATTRIBUTE_DEPRECATED= -DWIN32 -DCYGWINMSVC -Xcompiler -nologo -Xcompiler -DWIN32 -Xcompiler -D_WINDOWS -Xcompiler -utf-8 -Xcompiler -GR -Xcompiler -EHsc -Xcompiler -MP -Xcompiler -MD -Xcompiler -O2 -Xcompiler -Oi -Xcompiler -Gy -Xcompiler -DNDEBUG -Xcompiler -Z7   -GF -nologo -EHsc -Zc:wchar_t -utf-8 -std:c++17 -c   -Fostubdata.o .././../src/icu4c-78-cf37c79c4c.clean/source/stubdata/stubdata.cpp
Note: rebuild with "C:/vcpkg/downloads/tools/msys2/19f68f647e350a23/usr/bin/make VERBOSE=1 all" to show all compiler parameters.
stubdata.cpp
Makefile:142: update target 'icudt78.dll' due to: target does not exist
LINK.EXE -DLL -Xlinker -Xlinker -Xlinker -LIBPATH:D:/scrapper/build/vcpkg_installed/x64-windows/lib -Xlinker -Xlinker -Xlinker -machine:x64 -Xlinker -Xlinker -Xlinker -nologo -Xlinker -Xlinker -Xlinker -DEBUG -Xlinker -Xlinker -Xlinker -INCREMENTAL:NO -Xlinker -Xlinker -Xlinker -OPT:REF -Xlinker -Xlinker -Xlinker -OPT:ICF  -nologo -NOENTRY -IMPLIB:icudt.lib -out:icudt78.dll stubdata.o -lkernel32 -luser32 -lgdi32 -lwinspool -lshell32 -lole32 -loleaut32 -lcomdlg32 -ladvapi32 -lkernel32 -luser32 -lgdi32 -lwinspool -lshell32 -lole32 -loleaut32 -lcomdlg32 -ladvapi32
Microsoft (R) Incremental Linker Version 14.51.36243.0
Copyright (C) Microsoft Corporation.  All rights reserved.

LINK : warning LNK4044: unrecognized option '/Xlinker'; ignored
LINK : warning LNK4044: unrecognized option '/Xlinker'; ignored
LINK : warning LNK4044: unrecognized option '/Xlinker'; ignored
LINK : warning LNK4044: unrecognized option '/Xlinker'; ignored
LINK : warning LNK4044: unrecognized option '/Xlinker'; ignored
LINK : warning LNK4044: unrecognized option '/Xlinker'; ignored
LINK : warning LNK4044: unrecognized option '/Xlinker'; ignored
LINK : warning LNK4044: unrecognized option '/Xlinker'; ignored
LINK : warning LNK4044: unrecognized option '/Xlinker'; ignored
...
Skipped 2909 lines
...
LINK : warning LNK4044: unrecognized option '/Xlinker'; ignored
LINK : warning LNK4044: unrecognized option '/Xlinker'; ignored
LINK : warning LNK4044: unrecognized option '/Xlinker'; ignored
LINK : warning LNK4044: unrecognized option '/Xlinker'; ignored
LINK : warning LNK4044: unrecognized option '/Xlinker'; ignored
LINK : warning LNK4044: unrecognized option '/Xlinker'; ignored
LINK : warning LNK4044: unrecognized option '/Xlinker'; ignored
LINK : warning LNK4044: unrecognized option '/Xlinker'; ignored
LINK : warning LNK4044: unrecognized option '/Xlinker'; ignored
LINK : warning LNK4044: unrecognized option '/Xlinker'; ignored
LINK : warning LNK4044: unrecognized option '/Xlinker'; ignored
LINK : warning LNK4044: unrecognized option '/Xlinker'; ignored
LINK : warning LNK4044: unrecognized option '/Xlinker'; ignored
LINK : warning LNK4044: unrecognized option '/Xlinker'; ignored
LINK : warning LNK4044: unrecognized option '/Xlinker'; ignored
([ -e ../../bin/gencfu.exe.manifest ] && ( echo Embedding manifest into ../../bin/gencfu.exe && mt.exe -nologo -manifest ../../bin/gencfu.exe.manifest -outputresource:"../../bin/gencfu.exe;1" && rm -rf ../../bin/gencfu.exe.manifest )) || true
config.status: creating tools/gencfu/gencfu.1
make[2]: Leaving directory '/c/vcpkg/buildtrees/icu/x64-windows-rel/tools/gencfu'
C:/vcpkg/downloads/tools/msys2/19f68f647e350a23/usr/bin/make[1]: Making `all' in `gendict'
make[2]: Entering directory '/c/vcpkg/buildtrees/icu/x64-windows-rel/tools/gendict'
generating dependency information for ../.././../src/icu4c-78-cf37c79c4c.clean/source/tools/gendict/gendict.cpp
../.././../src/icu4c-78-cf37c79c4c.clean/source/config/mh-msys-msvc:140: update target 'gendict.o' due to: target does not exist
compile cl.exe   -DHAVE_DLOPEN=0 -DU_HAVE_MMAP=0 -DU_HAVE_DIRENT_H=0 -DU_HAVE_POPEN=0 -DU_HAVE_TZNAME=0 -DU_HAVE_WCSCPY=0  -DU_RELEASE=1 -D_CRT_SECURE_NO_DEPRECATE -I../.././../src/icu4c-78-cf37c79c4c.clean/source/common -I../.././../src/icu4c-78-cf37c79c4c.clean/source/tools/gendict/../toolutil -DU_ALL_IMPLEMENTATION -DU_ATTRIBUTE_DEPRECATED= -DWIN32 -DCYGWINMSVC -Xcompiler -nologo -Xcompiler -DWIN32 -Xcompiler -D_WINDOWS -Xcompiler -utf-8 -Xcompiler -GR -Xcompiler -EHsc -Xcompiler -MP -Xcompiler -MD -Xcompiler -O2 -Xcompiler -Oi -Xcompiler -Gy -Xcompiler -DNDEBUG -Xcompiler -Z7   -GF -nologo -EHsc -Zc:wchar_t -utf-8 -std:c++17 -c   -Fogendict.o ../.././../src/icu4c-78-cf37c79c4c.clean/source/tools/gendict/gendict.cpp
Makefile:85: update target 'gendict.1' due to: target does not exist
cd ../.. \
 && CONFIG_FILES=tools/gendict/gendict.1 CONFIG_HEADERS= /bin/sh ./config.status
gendict.cpp
Makefile:80: update target '../../bin/gendict.exe' due to: target does not exist
LINK.EXE -subsystem:console -Xlinker -Xlinker -Xlinker -LIBPATH:D:/scrapper/build/vcpkg_installed/x64-windows/lib -Xlinker -Xlinker -Xlinker -machine:x64 -Xlinker -Xlinker -Xlinker -nologo -Xlinker -Xlinker -Xlinker -DEBUG -Xlinker -Xlinker -Xlinker -INCREMENTAL:NO -Xlinker -Xlinker -Xlinker -OPT:REF -Xlinker -Xlinker -Xlinker -OPT:ICF  -nologo -out:../../bin/gendict.exe gendict.o ../../lib/icutu.lib ../../lib/icuin.lib ../../lib/icuuc.lib ../../stubdata/icudt.lib advapi32.lib 
Microsoft (R) Incremental Linker Version 14.51.36243.0
Copyright (C) Microsoft Corporation.  All rights reserved.

LINK : warning LNK4044: unrecognized option '/Xlinker'; ignored
LINK : warning LNK4044: unrecognized option '/Xlinker'; ignored
LINK : warning LNK4044: unrecognized option '/Xlinker'; ignored
LINK : warning LNK4044: unrecognized option '/Xlinker'; ignored
LINK : warning LNK4044: unrecognized option '/Xlinker'; ignored
LINK : warning LNK4044: unrecognized option '/Xlinker'; ignored
LINK : warning LNK4044: unrecognized option '/Xlinker'; ignored
LINK : warning LNK4044: unrecognized option '/Xlinker'; ignored
LINK : warning LNK4044: unrecognized option '/Xlinker'; ignored
LINK : warning LNK4044: unrecognized option '/Xlinker'; ignored
LINK : warning LNK4044: unrecognized option '/Xlinker'; ignored
LINK : warning LNK4044: unrecognized option '/Xlinker'; ignored
LINK : warning LNK4044: unrecognized option '/Xlinker'; ignored
LINK : warning LNK4044: unrecognized option '/Xlinker'; ignored
LINK : warning LNK4044: unrecognized option '/Xlinker'; ignored
LINK : warning LNK4044: unrecognized option '/Xlinker'; ignored
LINK : warning LNK4044: unrecognized option '/Xlinker'; ignored
LINK : warning LNK4044: unrecognized option '/Xlinker'; ignored
LINK : warning LNK4044: unrecognized option '/Xlinker'; ignored
LINK : warning LNK4044: unrecognized option '/Xlinker'; ignored
LINK : warning LNK4044: unrecognized option '/Xlinker'; ignored
([ -e ../../bin/gendict.exe.manifest ] && ( echo Embedding manifest into ../../bin/gendict.exe && mt.exe -nologo -manifest ../../bin/gendict.exe.manifest -outputresource:"../../bin/gendict.exe;1" && rm -rf ../../bin/gendict.exe.manifest )) || true
config.status: creating tools/gendict/gendict.1
make[2]: Leaving directory '/c/vcpkg/buildtrees/icu/x64-windows-rel/tools/gendict'
C:/vcpkg/downloads/tools/msys2/19f68f647e350a23/usr/bin/make[1]: Making `all' in `icuexportdata'
make[2]: Entering directory '/c/vcpkg/buildtrees/icu/x64-windows-rel/tools/icuexportdata'
generating dependency information for ../.././../src/icu4c-78-cf37c79c4c.clean/source/tools/icuexportdata/icuexportdata.cpp
../.././../src/icu4c-78-cf37c79c4c.clean/source/config/mh-msys-msvc:140: update target 'icuexportdata.o' due to: target does not exist
compile cl.exe   -DHAVE_DLOPEN=0 -DU_HAVE_MMAP=0 -DU_HAVE_DIRENT_H=0 -DU_HAVE_POPEN=0 -DU_HAVE_TZNAME=0 -DU_HAVE_WCSCPY=0  -DU_RELEASE=1 -D_CRT_SECURE_NO_DEPRECATE -I../.././../src/icu4c-78-cf37c79c4c.clean/source/tools/icuexportdata -I../.././../src/icu4c-78-cf37c79c4c.clean/source/common -I../.././../src/icu4c-78-cf37c79c4c.clean/source/tools/icuexportdata/../toolutil -DU_ALL_IMPLEMENTATION -DU_ATTRIBUTE_DEPRECATED= -DWIN32 -DCYGWINMSVC -Xcompiler -nologo -Xcompiler -DWIN32 -Xcompiler -D_WINDOWS -Xcompiler -utf-8 -Xcompiler -GR -Xcompiler -EHsc -Xcompiler -MP -Xcompiler -MD -Xcompiler -O2 -Xcompiler -Oi -Xcompiler -Gy -Xcompiler -DNDEBUG -Xcompiler -Z7   -GF -nologo -EHsc -Zc:wchar_t -utf-8 -std:c++17 -c   -Foicuexportdata.o ../.././../src/icu4c-78-cf37c79c4c.clean/source/tools/icuexportdata/icuexportdata.cpp
Makefile:83: update target 'icuexportdata.1' due to: target does not exist
cd ../.. \
 && CONFIG_FILES=tools/icuexportdata/icuexportdata.1 CONFIG_HEADERS= /bin/sh ./config.status
icuexportdata.cpp
config.status: creating tools/icuexportdata/icuexportdata.1
Makefile:78: update target '../../bin/icuexportdata.exe' due to: target does not exist
LINK.EXE -subsystem:console -Xlinker -Xlinker -Xlinker -LIBPATH:D:/scrapper/build/vcpkg_installed/x64-windows/lib -Xlinker -Xlinker -Xlinker -machine:x64 -Xlinker -Xlinker -Xlinker -nologo -Xlinker -Xlinker -Xlinker -DEBUG -Xlinker -Xlinker -Xlinker -INCREMENTAL:NO -Xlinker -Xlinker -Xlinker -OPT:REF -Xlinker -Xlinker -Xlinker -OPT:ICF  -nologo -out:../../bin/icuexportdata.exe icuexportdata.o ../../lib/icutu.lib ../../lib/icuin.lib ../../lib/icuuc.lib ../../stubdata/icudt.lib advapi32.lib 
Microsoft (R) Incremental Linker Version 14.51.36243.0
Copyright (C) Microsoft Corporation.  All rights reserved.

LINK : warning LNK4044: unrecognized option '/Xlinker'; ignored
LINK : warning LNK4044: unrecognized option '/Xlinker'; ignored
LINK : warning LNK4044: unrecognized option '/Xlinker'; ignored
LINK : warning LNK4044: unrecognized option '/Xlinker'; ignored
LINK : warning LNK4044: unrecognized option '/Xlinker'; ignored
LINK : warning LNK4044: unrecognized option '/Xlinker'; ignored
LINK : warning LNK4044: unrecognized option '/Xlinker'; ignored
LINK : warning LNK4044: unrecognized option '/Xlinker'; ignored
LINK : warning LNK4044: unrecognized option '/Xlinker'; ignored
LINK : warning LNK4044: unrecognized option '/Xlinker'; ignored
LINK : warning LNK4044: unrecognized option '/Xlinker'; ignored
LINK : warning LNK4044: unrecognized option '/Xlinker'; ignored
LINK : warning LNK4044: unrecognized option '/Xlinker'; ignored
LINK : warning LNK4044: unrecognized option '/Xlinker'; ignored
LINK : warning LNK4044: unrecognized option '/Xlinker'; ignored
LINK : warning LNK4044: unrecognized option '/Xlinker'; ignored
LINK : warning LNK4044: unrecognized option '/Xlinker'; ignored
LINK : warning LNK4044: unrecognized option '/Xlinker'; ignored
LINK : warning LNK4044: unrecognized option '/Xlinker'; ignored
LINK : warning LNK4044: unrecognized option '/Xlinker'; ignored
LINK : warning LNK4044: unrecognized option '/Xlinker'; ignored
([ -e ../../bin/icuexportdata.exe.manifest ] && ( echo Embedding manifest into ../../bin/icuexportdata.exe && mt.exe -nologo -manifest ../../bin/icuexportdata.exe.manifest -outputresource:"../../bin/icuexportdata.exe;1" && rm -rf ../../bin/icuexportdata.exe.manifest )) || true
make[2]: Leaving directory '/c/vcpkg/buildtrees/icu/x64-windows-rel/tools/icuexportdata'
make[2]: Entering directory '/c/vcpkg/buildtrees/icu/x64-windows-rel/tools'
make[2]: Nothing to be done for 'all-local'.
make[2]: Leaving directory '/c/vcpkg/buildtrees/icu/x64-windows-rel/tools'
make[1]: Leaving directory '/c/vcpkg/buildtrees/icu/x64-windows-rel/tools'
C:/vcpkg/downloads/tools/msys2/19f68f647e350a23/usr/bin/make[0]: Making `all' in `data'
make[1]: Entering directory '/c/vcpkg/buildtrees/icu/x64-windows-rel/data'
Makefile:343: update target 'icupkg.inc' due to: target does not exist
C:/vcpkg/downloads/tools/msys2/19f68f647e350a23/usr/bin/make -f pkgdataMakefile
Makefile:238: update target 'out/tmp/icudata.lst' due to: target does not exist
/bin/sh .././../src/icu4c-78-cf37c79c4c.clean/source/mkinstalldirs ./out/tmp ./out/build/icudt78l
make[2]: Entering directory '/c/vcpkg/buildtrees/icu/x64-windows-rel/data'
pkgdataMakefile:41: update target 'clean' due to: target does not exist
rm -rf icupkg.inc
pkgdataMakefile:22: update target 'all' due to: target does not exist
echo GENCCODE_ASSEMBLY_TYPE= >> icupkg.inc
echo SO=dll >> icupkg.inc
mkdir ./out
mkdir ./out/tmp
echo SOBJ=dll >> icupkg.inc
echo A=lib >> icupkg.inc
mkdir ./out/build
echo LIBPREFIX= >> icupkg.inc
mkdir ./out/build/icudt78l
echo "Unpacking .././../src/icu4c-78-cf37c79c4c.clean/source/data/in/icudt78l.dat and generating out/tmp/icudata.lst (list of data files)"
echo LIB_EXT_ORDER=78.dll >> icupkg.inc
Unpacking .././../src/icu4c-78-cf37c79c4c.clean/source/data/in/icudt78l.dat and generating out/tmp/icudata.lst (list of data files)
rm -rf out/tmp/icudata.lst
echo COMPILE="compile cl.exe   -DHAVE_DLOPEN=0 -DU_HAVE_MMAP=0 -DU_HAVE_DIRENT_H=0 -DU_HAVE_POPEN=0 -DU_HAVE_TZNAME=0 -DU_HAVE_WCSCPY=0  -DU_RELEASE=1 -D_CRT_SECURE_NO_DEPRECATE -DU_ALL_IMPLEMENTATION -DU_ATTRIBUTE_DEPRECATED= -DWIN32 -DCYGWINMSVC -Xcompiler -nologo -Xcompiler -DWIN32 -Xcompiler -D_WINDOWS -Xcompiler -utf-8 -Xcompiler -MP -Xcompiler -MD -Xcompiler -O2 -Xcompiler -Oi -Xcompiler -Gy -Xcompiler -DNDEBUG -Xcompiler -Z7 -W4 -W4   -GF -nologo -utf-8 -c" >> icupkg.inc
PATH=../lib:../stubdata:../tools/ctestfw:$PATH  ../bin/icupkg -d ./out/build/icudt78l --list -x \* .././../src/icu4c-78-cf37c79c4c.clean/source/data/in/icudt78l.dat -o out/tmp/icudata.lst
echo LIBFLAGS="-I.././../src/icu4c-78-cf37c79c4c.clean/source/common -I../common  " >> icupkg.inc
echo GENLIB="LINK.EXE -DLL -Xlinker -Xlinker -Xlinker -LIBPATH:D:/scrapper/build/vcpkg_installed/x64-windows/lib -Xlinker -Xlinker -Xlinker -machine:x64 -Xlinker -Xlinker -Xlinker -nologo -Xlinker -Xlinker -Xlinker -DEBUG -Xlinker -Xlinker -Xlinker -INCREMENTAL:NO -Xlinker -Xlinker -Xlinker -OPT:REF -Xlinker -Xlinker -Xlinker -OPT:ICF  -nologo" >> icupkg.inc
echo LDICUDTFLAGS=-NOENTRY >> icupkg.inc
echo LD_SONAME=-IMPLIB: >> icupkg.inc
echo RPATH_FLAGS= >> icupkg.inc
echo BIR_LDFLAGS= >> icupkg.inc
echo AR=ar-lib lib.exe >> icupkg.inc
echo ARFLAGS=-machine:x64 -nologo cr r >> icupkg.inc
echo RANLIB=ls -s >> icupkg.inc
echo INSTALL_CMD=/usr/bin/install -c >> icupkg.inc
make[2]: Leaving directory '/c/vcpkg/buildtrees/icu/x64-windows-rel/data'
Makefile:215: update target 'out/tmp/icudata.res' due to: target does not exist
rc.exe -i.././../src/icu4c-78-cf37c79c4c.clean/source/data/../common -i../common -foout/tmp/icudata.res   -DHAVE_DLOPEN=0 -DU_HAVE_MMAP=0 -DU_HAVE_DIRENT_H=0 -DU_HAVE_POPEN=0 -DU_HAVE_TZNAME=0 -DU_HAVE_WCSCPY=0  -DU_RELEASE=1 -D_CRT_SECURE_NO_DEPRECATE .././../src/icu4c-78-cf37c79c4c.clean/source/data/misc/icudata.rc
Microsoft (R) Windows (R) Resource Compiler Version 10.0.10011.16384
Copyright (C) Microsoft Corporation.  All rights reserved.

Makefile:235: update target 'build-local' due to: target does not exist
echo timestamp > build-local
Makefile:162: update target 'packagedata' due to: target does not exist
PATH=../stubdata:../tools/ctestfw:../lib:$PATH  ../bin/pkgdata -O ../data/icupkg.inc -q -c -s /c/vcpkg/buildtrees/icu/x64-windows-rel/data/out/build/icudt78l -d ../lib -e icudt78  -T ./out/tmp -p icudt78l -m dll -r 78 -L icudt ./out/tmp/icudata.lst
LINK : warning LNK4068: /MACHINE not specified; defaulting to X64
   Creating library ../lib/icudt.lib and object ../lib/icudt.exp
pkgdata: bash -c "compile cl.exe   -DHAVE_DLOPEN=0 -DU_HAVE_MMAP=0 -DU_HAVE_DIRENT_H=0 -DU_HAVE_POPEN=0 -DU_HAVE_TZNAME=0 -DU_HAVE_WCSCPY=0  -DU_RELEASE=1 -D_CRT_SECURE_NO_DEPRECATE -DU_ALL_IMPLEMENTATION -DU_ATTRIBUTE_DEPRECATED= -DWIN32 -DCYGWINMSVC -Xcompiler -nologo -Xcompiler -DWIN32 -Xcompiler -D_WINDOWS -Xcompiler -utf-8 -Xcompiler -MP -Xcompiler -MD -Xcompiler -O2 -Xcompiler -Oi -Xcompiler -Gy -Xcompiler -DNDEBUG -Xcompiler -Z7 -W4 -W4   -GF -nologo -utf-8 -c oma.c -o oma.obj"
genccode: using architecture cpu=0 bits=64 big-endian=0
pkgdata: link.exe /nologo /release /out:"../lib/icudt78.dll"  /NXCOMPAT /DYNAMICBASE /DLL /NOENTRY /MANIFEST:NO /implib:"../lib/icudt.lib" "./out/tmp/icudt78l_dat.obj" "./out/tmp/icudata.res"
echo timestamp > packagedata
make[1]: Leaving directory '/c/vcpkg/buildtrees/icu/x64-windows-rel/data'
C:/vcpkg/downloads/tools/msys2/19f68f647e350a23/usr/bin/make[0]: Making `all' in `extra'
make[1]: Entering directory '/c/vcpkg/buildtrees/icu/x64-windows-rel/extra'
Makefile:49: update target 'all-recursive' due to: target is .PHONY
dot_seen=no; \
target=`echo all-recursive | sed s/-recursive//`; \
list='uconv'; for subdir in $list; do \
  echo "C:/vcpkg/downloads/tools/msys2/19f68f647e350a23/usr/bin/make[1]: Making \`$target' in \`$subdir'"; \
  if test "$subdir" = "."; then \
    dot_seen=yes; \
    local_target="$target-local"; \
  else \
    local_target="$target"; \
  fi; \
  (cd $subdir && C:/vcpkg/downloads/tools/msys2/19f68f647e350a23/usr/bin/make $local_target) || exit; \
done; \
if test "$dot_seen" = "no"; then \
  C:/vcpkg/downloads/tools/msys2/19f68f647e350a23/usr/bin/make "$target-local" || exit; \
fi
C:/vcpkg/downloads/tools/msys2/19f68f647e350a23/usr/bin/make[1]: Making `all' in `uconv'
make[2]: Entering directory '/c/vcpkg/buildtrees/icu/x64-windows-rel/extra/uconv'
Makefile:137: update target 'build-dir' due to: target is .PHONY
/bin/sh ../.././../src/icu4c-78-cf37c79c4c.clean/source/mkinstalldirs uconvmsg
../.././../src/icu4c-78-cf37c79c4c.clean/source/config/mh-msys-msvc:140: update target 'uconv.o' due to: target does not exist
compile cl.exe   -DHAVE_DLOPEN=0 -DU_HAVE_MMAP=0 -DU_HAVE_DIRENT_H=0 -DU_HAVE_POPEN=0 -DU_HAVE_TZNAME=0 -DU_HAVE_WCSCPY=0  -DU_RELEASE=1 -D_CRT_SECURE_NO_DEPRECATE -I../.././../src/icu4c-78-cf37c79c4c.clean/source/extra/uconv -I../.././../src/icu4c-78-cf37c79c4c.clean/source/common -I../.././../src/icu4c-78-cf37c79c4c.clean/source/i18n -I../.././../src/icu4c-78-cf37c79c4c.clean/source/extra/uconv/../toolutil -DUNISTR_FROM_CHAR_EXPLICIT=explicit -DUNISTR_FROM_STRING_EXPLICIT=explicit -DU_ALL_IMPLEMENTATION -DU_ATTRIBUTE_DEPRECATED= -DWIN32 -DCYGWINMSVC -DUCONVMSG_LINK=uconvmsg -Xcompiler -nologo -Xcompiler -DWIN32 -Xcompiler -D_WINDOWS -Xcompiler -utf-8 -Xcompiler -GR -Xcompiler -EHsc -Xcompiler -MP -Xcompiler -MD -Xcompiler -O2 -Xcompiler -Oi -Xcompiler -Gy -Xcompiler -DNDEBUG -Xcompiler -Z7   -GF -nologo -EHsc -Zc:wchar_t -utf-8 -std:c++17 -c   -Fouconv.o ../.././../src/icu4c-78-cf37c79c4c.clean/source/extra/uconv/uconv.cpp
../.././../src/icu4c-78-cf37c79c4c.clean/source/config/mh-msys-msvc:135: update target 'uwmsg.o' due to: target does not exist
compile cl.exe   -DHAVE_DLOPEN=0 -DU_HAVE_MMAP=0 -DU_HAVE_DIRENT_H=0 -DU_HAVE_POPEN=0 -DU_HAVE_TZNAME=0 -DU_HAVE_WCSCPY=0  -DU_RELEASE=1 -D_CRT_SECURE_NO_DEPRECATE -I../.././../src/icu4c-78-cf37c79c4c.clean/source/extra/uconv -I../.././../src/icu4c-78-cf37c79c4c.clean/source/common -I../.././../src/icu4c-78-cf37c79c4c.clean/source/i18n -I../.././../src/icu4c-78-cf37c79c4c.clean/source/extra/uconv/../toolutil -DUNISTR_FROM_CHAR_EXPLICIT=explicit -DUNISTR_FROM_STRING_EXPLICIT=explicit -DU_ALL_IMPLEMENTATION -DU_ATTRIBUTE_DEPRECATED= -DWIN32 -DCYGWINMSVC -DUCONVMSG_LINK=uconvmsg -Xcompiler -nologo -Xcompiler -DWIN32 -Xcompiler -D_WINDOWS -Xcompiler -utf-8 -Xcompiler -MP -Xcompiler -MD -Xcompiler -O2 -Xcompiler -Oi -Xcompiler -Gy -Xcompiler -DNDEBUG -Xcompiler -Z7 -W4 -W4   -GF -nologo -utf-8 -c   -Fouwmsg.o ../.././../src/icu4c-78-cf37c79c4c.clean/source/extra/uconv/uwmsg.c
mkdir uconvmsg
make[2]: Leaving directory '/c/vcpkg/buildtrees/icu/x64-windows-rel/extra/uconv'
make[1]: Leaving directory '/c/vcpkg/buildtrees/icu/x64-windows-rel/extra'
```
</details>

**Additional context**

<details><summary>vcpkg.json</summary>

```
{
  "name": "scrapper",
  "version": "2.0.0",
  "dependencies": [
    {
      "name": "curl",
      "features": [
        "ssl",
        "brotli"
      ]
    },
    "qtbase"
  ]
}

```
</details>
