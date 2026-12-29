# The port of vcpkg builds all of FFmpeg; the game needs a reader and three decoders. No GPL parts: --enable-gpl is not given.
vcpkg_check_linkage(ONLY_STATIC_LIBRARY)
vcpkg_from_github(
    OUT_SOURCE_PATH SOURCE_PATH
    REPO ffmpeg/ffmpeg
    REF "n${VERSION}"
    SHA512 07f011a15b40b3620dddd438be595952858c10868c799a50fda2adc14dbf605a47fe2819db387d9bf6fbf960b7182b6f1648bd933b5bf62f6f6db7153a0fe822
)

set(OPTIONS --disable-everything --disable-autodetect --disable-programs --disable-doc --disable-debug --disable-network
    --disable-asm --disable-avdevice --disable-avfilter --disable-swscale --disable-swresample --enable-pic
    --enable-demuxer=bink --enable-decoder=bink --enable-decoder=binkaudio_dct --enable-decoder=binkaudio_rdft
    --enable-protocol=file)

if(VCPKG_HOST_IS_WINDOWS)
    vcpkg_acquire_msys(MSYS_ROOT PACKAGES make diffutils)
    set(BASH "${MSYS_ROOT}/usr/bin/bash.exe")
    vcpkg_add_to_path("${MSYS_ROOT}/usr/bin")   # after the compiler's folder, which has a link.exe too
else()
    find_program(BASH bash REQUIRED)
endif()
if(VCPKG_TARGET_IS_WINDOWS)
    if(VCPKG_CRT_LINKAGE STREQUAL "dynamic")
        set(CRT -MD)
    else()
        set(CRT -MT)
    endif()
    list(APPEND OPTIONS --toolchain=msvc --target-os=win32 --arch=${VCPKG_TARGET_ARCHITECTURE} --extra-cflags=${CRT})
elseif(VCPKG_TARGET_ARCHITECTURE STREQUAL "x86")
    list(APPEND OPTIONS --arch=x86 --enable-cross-compile --target-os=linux --extra-cflags=-m32 --extra-ldflags=-m32)
endif()

set(BUILD "${CURRENT_BUILDTREES_DIR}/${TARGET_TRIPLET}-rel")
file(REMOVE_RECURSE "${BUILD}")
file(MAKE_DIRECTORY "${BUILD}")
file(RELATIVE_PATH SOURCE "${BUILD}" "${SOURCE_PATH}")   # a drive letter would end a target in a makefile
file(RELATIVE_PATH PREFIX "${BUILD}" "${CURRENT_PACKAGES_DIR}")
list(JOIN OPTIONS " " OPTIONS)
vcpkg_execute_required_process(
    COMMAND "${BASH}" --noprofile --norc -c "${SOURCE}/configure --prefix=${PREFIX} ${OPTIONS}"
    WORKING_DIRECTORY "${BUILD}" LOGNAME configure-${TARGET_TRIPLET})
vcpkg_execute_required_process(
    COMMAND "${BASH}" --noprofile --norc -c "make -j${VCPKG_CONCURRENCY} && make install"
    WORKING_DIRECTORY "${BUILD}" LOGNAME build-${TARGET_TRIPLET})

file(REMOVE_RECURSE "${CURRENT_PACKAGES_DIR}/share" "${CURRENT_PACKAGES_DIR}/lib/pkgconfig")
set(VCPKG_POLICY_MISMATCHED_NUMBER_OF_BINARIES enabled)   # no debug build
vcpkg_install_copyright(FILE_LIST "${SOURCE_PATH}/LICENSE.md" "${SOURCE_PATH}/COPYING.LGPLv2.1")
