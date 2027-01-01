#!/bin/bash
# unix.sh x64|x86|arm64|armhf|macos FOLDER : the program of a package for Linux or macOS, FOLDER/TARGET/RaymanM, with all libraries in it
#
# In the versions of the packages for Windows (vcpkg.json), built here without vcpkg, because they are compiled for other processors too.
# What the program still asks the system for is the C library: a package for Linux is built on Debian 12 (glibc 2.36), with the
# cross compilers and the -dev packages of X11, Wayland, ALSA, PulseAudio, PipeWire, D-Bus and udev for the target; SDL loads those while it runs.
# macOS: on an Intel Mac, for macOS 11 and later. CMake, Ninja and nasm have to be there.
set -eo pipefail
target=$1; root=$(cd "$(dirname "$0")/../.." && pwd); mkdir -p "$2"; out=$(cd "$2" && pwd); work=$out/$target; prefix=$work/libraries
[ -n "$target" ] && mkdir -p "$out/sources" "$work" "$prefix"
jobs=${JOBS:-4}; cross=; common=(-G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH=$prefix -DCMAKE_POSITION_INDEPENDENT_CODE=ON)
case $target in
 x64)   cross=x86_64-linux-gnu; processor=x86_64;;
 x86)   cross=i686-linux-gnu; processor=i686; libraries=i386-linux-gnu;;
 arm64) cross=aarch64-linux-gnu; processor=aarch64;;
 armhf) cross=arm-linux-gnueabihf; processor=armv7;;
 macos) export MACOSX_DEPLOYMENT_TARGET=11.0; flags=-ffile-prefix-map=$root=.;;   # built in a user's folder, whose name is not to be in the program
 *) sed -n 2,8p "$0"; exit 1;;
esac
if [ -n "$cross" ]; then
  export PKG_CONFIG_LIBDIR=/usr/lib/${libraries:-$cross}/pkgconfig:/usr/share/pkgconfig
  common+=(-DCMAKE_SYSTEM_NAME=Linux -DCMAKE_SYSTEM_PROCESSOR=$processor -DCMAKE_C_COMPILER=$cross-gcc -DCMAKE_CXX_COMPILER=$cross-g++ -DCMAKE_LIBRARY_ARCHITECTURE=${libraries:-$cross})
  ffmpeg=(--enable-cross-compile --cross-prefix=$cross- --target-os=linux --arch=$processor)
fi

# NAME REPOSITORY TAG SHA512: unpacked in $work/NAME
source() {
  local file=$out/sources/$1-${3##*[a-z-]}.tar.gz
  [ -f "$file" ] || curl -sfL "https://github.com/$2/archive/$3.tar.gz" -o "$file"
  echo "$4  $file" | { command -v sha512sum > /dev/null && sha512sum -c --quiet || shasum -a 512 -c --quiet; }
  [ -d "$work/$1" ] || { mkdir "$work/$1.new"; tar xzf "$file" -C "$work/$1.new" --strip-components 1; mv "$work/$1.new" "$work/$1"; }
}
source ffmpeg ffmpeg/ffmpeg n9.1 \
  07f011a15b40b3620dddd438be595952858c10868c799a50fda2adc14dbf605a47fe2819db387d9bf6fbf960b7182b6f1648bd933b5bf62f6f6db7153a0fe822
source libjpeg-turbo libjpeg-turbo/libjpeg-turbo 3.2.1 \
  680b97652a51846e1965e70b5498f74ebf9e6eaa31c122546ba7b8eff9fa6b6eb85972802970e94cce4f539518ad421395eaffe121bce7ad7b8f23a9ab9731ef
source sdl3 libsdl-org/SDL release-3.4.20 \
  8b2c4596f51a2e49e0b54629f440b17952562ec0d403e7852b0148487c89a0f2a28cfe0e700a6bb3278b0191d3eff30b5e0cddc2498783180c16806d4b943173
source zlib madler/zlib v1.4 \
  67f3ce120210a69aa05cece6f76d5f45b50d947c095169f0d699732d0182d7d04aec1af56a3fc6bbcc2af91a57e099cd73980b17f7d96ad90aeabbeaafbf1cbc
source libpng pnggroup/libpng v1.6.59 \
  2d753e764846a0a75a10f2a00c6f4ae23d2ae37237c69d59d5e619da3f143d59f4ea9ce29c1fb39435df1cef77877c83b042a2275934c353a6603061da2d2dd9

# NAME OPTIONS
library() {
  local name=$1; shift
  [ -f "$work/$name.done" ] && return
  cmake -S "$work/$name" -B "$work/$name/build-rm" "${common[@]}" -DCMAKE_INSTALL_PREFIX="$prefix" -DCMAKE_INSTALL_LIBDIR=lib "$@"
  cmake --build "$work/$name/build-rm" -j "$jobs"; cmake --install "$work/$name/build-rm"; touch "$work/$name.done"
}
library zlib -DZLIB_BUILD_SHARED=OFF -DZLIB_BUILD_TESTING=OFF
library libpng -DPNG_SHARED=OFF -DPNG_TESTS=OFF -DPNG_TOOLS=OFF -DPNG_FRAMEWORK=OFF -DZLIB_ROOT="$prefix" -DZLIB_LIBRARY="$prefix/lib/libz.a" -DZLIB_INCLUDE_DIR="$prefix/include"
library libjpeg-turbo -DENABLE_SHARED=OFF -DWITH_TURBOJPEG=OFF
library sdl3 -DSDL_SHARED=OFF -DSDL_STATIC=ON -DSDL_TEST_LIBRARY=OFF -DSDL_TESTS=OFF -DSDL_EXAMPLES=OFF -DSDL_HIDAPI_LIBUSB=OFF
if [ ! -f "$work/ffmpeg.done" ]; then
  options=$(tr -d '\r' < "$root/ports/ffmpeg/portfile.cmake" | sed -n '/^set(OPTIONS/,/)$/p' | tr -d '()' | sed 's/^setOPTIONS//')   # the same parts as in the packages for Windows
  (cd "$work/ffmpeg" && ./configure --prefix="$prefix" $options "${ffmpeg[@]}" && make -j "$jobs" && make install); touch "$work/ffmpeg.done"
fi
linker=; [ -n "$cross" ] && linker="-static-libstdc++ -static-libgcc"
cmake -S "$root" -B "$work/build" "${common[@]}" -DCMAKE_EXE_LINKER_FLAGS="$linker" -DCMAKE_C_FLAGS="-Wno-error=overflow $flags" -DCMAKE_CXX_FLAGS="$flags" -DZLIB_LIBRARY="$prefix/lib/libz.a" -DZLIB_INCLUDE_DIR="$prefix/include"
cmake --build "$work/build" -j "$jobs" --target RaymanM
if [ -n "$cross" ]; then $cross-strip -o "$work/RaymanM" "$work/build/RaymanM"; else strip -S -o "$work/RaymanM" "$work/build/RaymanM"; codesign -f -s - "$work/RaymanM"; fi
mkdir -p "$work/licenses"; cp "$work/zlib/LICENSE" "$work/licenses/zlib.txt"; cp "$work/libpng/LICENSE" "$work/licenses/libpng.txt"; cp "$work/libjpeg-turbo/LICENSE.md" "$work/licenses/libjpeg-turbo.txt"
cp "$work/sdl3/LICENSE.txt" "$work/licenses/sdl3.txt"; cat "$work/ffmpeg/LICENSE.md" "$work/ffmpeg/COPYING.LGPLv2.1" > "$work/licenses/ffmpeg.txt"
echo "$work/RaymanM"
