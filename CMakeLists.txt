# Rayman M, 32-bit Windows, with a current MSVC or clang-cl. tools/build.py sets up the compiler and calls this.
cmake_minimum_required(VERSION 3.25)
project(RaymanM C CXX)

if(NOT CMAKE_SIZEOF_VOID_P EQUAL 4)
  message(FATAL_ERROR "32-bit x86 only until Phase 6 of docs/PLAN.md")
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_MSVC_RUNTIME_LIBRARY MultiThreadedDLL)

file(GLOB_RECURSE RM_SOURCES CONFIGURE_DEPENDS src/*.c src/*.cpp)
# until its item of the plan is done: the harness hooks
list(APPEND RM_SOURCES tools/ref/hook.c)
add_executable(RaymanM WIN32 ${RM_SOURCES})
find_package(JPEG REQUIRED)
find_package(PNG REQUIRED)
find_package(SDL3 CONFIG REQUIRED)
find_library(AVFORMAT avformat REQUIRED)   # ports/ffmpeg
find_library(AVCODEC avcodec REQUIRED)
find_library(AVUTIL avutil REQUIRED)
# the tests of the network code, of the input devices, of the renderer (against Direct3D 8) and of the arithmetic: all objects of the game with another main; the one of the files needs two
add_executable(nettest tests/nettest.cpp $<FILTER:$<TARGET_OBJECTS:RaymanM>,EXCLUDE,app/main>)
add_executable(inputtest tests/inputtest.c $<FILTER:$<TARGET_OBJECTS:RaymanM>,EXCLUDE,app/main>)
add_executable(rendertest tests/rendertest.c $<FILTER:$<TARGET_OBJECTS:RaymanM>,EXCLUDE,app/main>)
add_executable(mathtest tests/mathtest.c $<FILTER:$<TARGET_OBJECTS:RaymanM>,EXCLUDE,app/main>)
add_executable(filetest tests/filetest.c src/FIL/Specif/PC_Path.c src/FIL/Specif/PC_Directory.c)
foreach(target RaymanM nettest inputtest rendertest mathtest filetest)
  target_sources(${target} PRIVATE src/app/RaymanM.manifest)
  target_include_directories(${target} PRIVATE include)
  target_compile_definitions(${target} PRIVATE WIN32 _DLL_COMPILATION_MODE D_USE_LIPSYNC _CRT_SECURE_NO_WARNINGS
    _CRT_NONSTDC_NO_WARNINGS _WINSOCK_DEPRECATED_NO_WARNINGS)
  # the sound library asks for a singleton while that is being constructed: with the locks of C++11 it would wait for itself
  target_compile_options(${target} PRIVATE $<$<COMPILE_LANGUAGE:CXX>:/Zc:threadSafeInit->)
  target_compile_options(${target} PRIVATE /W0 /Gy)
  # a call without a declaration, or against its declaration, is an error (clang's own defaults)
  target_compile_options(${target} PRIVATE $<$<AND:$<COMPILE_LANGUAGE:C>,$<C_COMPILER_ID:MSVC>>:/we4013 /we4020 /we4024 /we4028
    /we4029 /we4047 /we4133>)
  target_link_libraries(${target} PRIVATE JPEG::JPEG PNG::PNG SDL3::SDL3-static winmm ws2_32 iphlpapi
    ${AVFORMAT} ${AVCODEC} ${AVUTIL} bcrypt legacy_stdio_definitions)
  target_link_options(${target} PRIVATE /DEBUG /OPT:REF /MAP /SAFESEH:NO)
endforeach()
