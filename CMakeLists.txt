# Rayman M for Windows (a current MSVC or clang-cl) and Linux (gcc or clang), 32-bit and 64-bit, x86 or ARM, and for
# macOS. tools/build.py sets up the compiler and calls this. For the Wii with devkitPro's Wii.cmake (docs/CONSOLES.md).
cmake_minimum_required(VERSION 3.25)
project(RaymanM C CXX)

set(CMAKE_CXX_STANDARD 17)
if(NOT WIN32)
  set(CMAKE_C_STANDARD 17)   # C23 knows no functions without a list of their arguments
endif()
set(CMAKE_MSVC_RUNTIME_LIBRARY MultiThreadedDLL)

file(GLOB_RECURSE RM_SOURCES CONFIGURE_DEPENDS src/*.c src/*.cpp)
# the hooks of the test harness; the others have their own in src/app/Specif
if(WIN32)
  list(APPEND RM_SOURCES tools/ref/hook.c)
endif()
if(NINTENDO_WII)   # has files of its own for these, WII_*
  list(FILTER RM_SOURCES EXCLUDE REGEX "/(LNX_[^/]*|SDL_Render|SDL_main|VID_Specif)\\.")
endif()
add_executable(RaymanM WIN32 ${RM_SOURCES})
find_package(JPEG REQUIRED)
find_package(PNG REQUIRED)
find_package(SDL3 CONFIG REQUIRED)
if(NINTENDO_WII)
  target_include_directories(RaymanM PRIVATE include)
  target_compile_definitions(RaymanM PRIVATE _DLL_COMPILATION_MODE D_USE_LIPSYNC)
  target_compile_options(RaymanM PRIVATE -ffp-contract=off -fsigned-char -fno-strict-aliasing -fwrapv -g -w
    $<$<COMPILE_LANGUAGE:CXX>:-fno-threadsafe-statics>)
  target_link_libraries(RaymanM PRIVATE JPEG::JPEG PNG::PNG SDL3::SDL3 wiisocket m)
  target_link_options(RaymanM PRIVATE LINKER:--wrap=time,--gc-sections)   # src/app/Specif/WII_hook.c
  ogc_create_dol(RaymanM)
  return()
endif()
find_library(AVFORMAT avformat REQUIRED)   # ports/ffmpeg
find_library(AVCODEC avcodec REQUIRED)
find_library(AVUTIL avutil REQUIRED)
# the tests of the network code and of the arithmetic, on Windows also of the input devices (they reach into a static SDL) and of the
# renderer (against Direct3D 8): all objects of the game with another main; those of the files and of the loaders need few
add_executable(nettest tests/nettest.cpp $<FILTER:$<TARGET_OBJECTS:RaymanM>,EXCLUDE,app/Specif/SDL_main>)
add_executable(netfuzz tests/netfuzz.cpp $<FILTER:$<TARGET_OBJECTS:RaymanM>,EXCLUDE,app/Specif/SDL_main>)
add_executable(ordertest tests/ordertest.cpp $<FILTER:$<TARGET_OBJECTS:RaymanM>,EXCLUDE,app/Specif/SDL_main>)
add_executable(mathtest tests/mathtest.c $<FILTER:$<TARGET_OBJECTS:RaymanM>,EXCLUDE,app/Specif/SDL_main>)
add_executable(filetest tests/filetest.c src/FIL/Specif/PC_Path.c src/FIL/Specif/PC_Directory.c)
file(GLOB RM_LOADERS CONFIGURE_DEPENDS src/*/[Ss]pecif/Load*.c)
add_executable(loadtest tests/loadtest.c ${RM_LOADERS} src/AI/Specif/ConvEdit.c src/GAM/Edition.c src/FIL/Specif/PC_Path.c)
add_executable(turnlink tests/turnlink.c src/app/Specif/PC_turns.c src/app/Specif/LNX_turns.c)
set(RM_TARGETS RaymanM nettest netfuzz ordertest mathtest filetest loadtest turnlink)
if(WIN32)
  add_executable(inputtest tests/inputtest.c $<FILTER:$<TARGET_OBJECTS:RaymanM>,EXCLUDE,app/Specif/SDL_main>)
  add_executable(rendertest tests/rendertest.c $<FILTER:$<TARGET_OBJECTS:RaymanM>,EXCLUDE,app/Specif/SDL_main>)
  list(APPEND RM_TARGETS inputtest rendertest)
endif()
# clang and gcc: every warning is an error, but for the kinds that are the style of the original: names not used, types mixed, switches
# that name only some values or run on into the next one
set(RM_WARNINGS $<IF:$<BOOL:${MSVC}>,/W4,-Wall> -Wextra -Werror -Wno-unused-parameter -Wno-unused-variable -Wno-unused-but-set-variable -Wno-unused-function
  -Wno-unused-value -Wno-switch -Wno-implicit-fallthrough -Wno-missing-braces -Wno-sign-compare -Wno-char-subscripts -Wno-multichar
  -Wno-type-limits -Wno-write-strings $<IF:$<COMPILE_LANGUAGE:C>,-Wno-pointer-sign,-Wno-deprecated-copy>)
if(CMAKE_C_COMPILER_ID MATCHES "Clang")
  list(APPEND RM_WARNINGS -Wno-self-assign -Wno-bitwise-instead-of-logical -Wno-microsoft-enum-forward-reference -Wno-deprecated-non-prototype -Wno-writable-strings
    -Wno-tautological-unsigned-zero-compare -Wno-four-char-constants -Wno-unused-const-variable)
  if(APPLE)
    list(APPEND RM_WARNINGS -Wno-deprecated-declarations)   # sprintf, as _CRT_SECURE_NO_WARNINGS
  endif()
else()
  list(APPEND RM_WARNINGS -Wno-sequence-point -Wno-maybe-uninitialized -Wno-unused-result -Wno-stringop-truncation
    -Wno-unused-const-variable -Wno-cast-function-type $<$<COMPILE_LANGUAGE:C>:-Wno-old-style-declaration>)
endif()
foreach(target ${RM_TARGETS})
  target_include_directories(${target} PRIVATE include)
  target_compile_definitions(${target} PRIVATE _DLL_COMPILATION_MODE D_USE_LIPSYNC)
  if(NOT MSVC OR CMAKE_C_COMPILER_ID STREQUAL "Clang")
    target_compile_options(${target} PRIVATE ${RM_WARNINGS})
  endif()
  if(WIN32)
    target_sources(${target} PRIVATE src/app/RaymanM.manifest)
    target_compile_definitions(${target} PRIVATE WIN32 _CRT_SECURE_NO_WARNINGS _CRT_NONSTDC_NO_WARNINGS _WINSOCK_DEPRECATED_NO_WARNINGS)
    # the sound library asks for a singleton while that is being constructed: with the locks of C++11 it would wait for itself
    target_compile_options(${target} PRIVATE $<$<COMPILE_LANGUAGE:CXX>:/Zc:threadSafeInit->)
    target_compile_options(${target} PRIVATE /Gy)
    # a call without a declaration, or against its declaration, is an error (clang's own defaults)
    if(MSVC AND NOT CMAKE_C_COMPILER_ID STREQUAL "Clang")
      target_compile_options(${target} PRIVATE $<$<COMPILE_LANGUAGE:C>:/we4013 /we4020 /we4024 /we4028 /we4029 /we4047 /we4133>)
      # every warning is an error, but for the kinds that are the style of the original: names not used or used twice, types mixed
      target_compile_options(${target} PRIVATE /W4 /WX /wd4018 /wd4057 /wd4100 /wd4101 /wd4113 /wd4115 /wd4152 /wd4189 /wd4201 /wd4206
        /wd4244 /wd4245 /wd4267 /wd4310 /wd4324 /wd4389 /wd4456 /wd4457 /wd4459 /wd4701 /wd4805)
    endif()
    target_link_libraries(${target} PRIVATE JPEG::JPEG PNG::PNG SDL3::SDL3-static winmm ws2_32 iphlpapi
      ${AVFORMAT} ${AVCODEC} ${AVUTIL} bcrypt legacy_stdio_definitions)
    target_link_options(${target} PRIVATE /DEBUG /OPT:REF /MAP $<$<EQUAL:${CMAKE_SIZEOF_VOID_P},4>:/SAFESEH:NO>)
  else()
    # as the code expects it from Microsoft's compiler: SSE2 and nothing kept in more digits, char with a sign, any type at any
    # address, numbers that wrap around; singletons as above
    if(CMAKE_SYSTEM_PROCESSOR MATCHES "86")
      target_compile_options(${target} PRIVATE -msse2 -mfpmath=sse)
    endif()
    target_compile_options(${target} PRIVATE -ffp-contract=off -fsigned-char -fno-strict-aliasing -fwrapv -g
      $<$<COMPILE_LANGUAGE:CXX>:-fno-threadsafe-statics>)
    if(CMAKE_C_COMPILER_ID STREQUAL "GNU" AND CMAKE_C_COMPILER_VERSION VERSION_LESS 14)
      # gcc 12 leaves out the rounding of two doubles to float and back: another game (14 is right, 13 was not tried)
      target_compile_options(${target} PRIVATE -fno-tree-slp-vectorize)
    endif()
    target_link_libraries(${target} PRIVATE JPEG::JPEG PNG::PNG SDL3::SDL3 ${AVFORMAT} ${AVCODEC} ${AVUTIL} m)
    if(NOT APPLE AND NOT target MATCHES "filetest|loadtest|turnlink")
      target_link_options(${target} PRIVATE LINKER:--wrap=time,--wrap=getifaddrs,--wrap=recvfrom   # src/app/Specif/LNX_hook.c
        LINKER:--export-dynamic-symbol=REGRESS_fn_bShot,--export-dynamic-symbol=REGRESS_fn_ulFrame)   # tools/ref/nodraw.c
    endif()
  endif()
endforeach()
