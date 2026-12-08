cmake_minimum_required(VERSION 4.0)

find_package(cmake-fetch REQUIRED PATHS node_modules/cmake-fetch)
find_package(cmake-harden REQUIRED PATHS node_modules/cmake-harden)
find_package(cmake-prelude REQUIRED PATHS node_modules/cmake-prelude)
find_package(cmake-test REQUIRED PATHS node_modules/cmake-test)

project(tt LANGUAGES C VERSION 0.0.0)

fetch_package("github:libuv/libuv@1.53.0")

add_library_targets(
  tt
  HEADERS
    include/tt.h
    include/tt/unix.h
    include/tt/win.h
  FEATURES
    c_std_99
  SOURCES
    src/pty.c
  LINK
    STATIC
      uv_a
    SHARED
      uv
  DEPENDENCIES
    libuv 1.53.0
)

harden(tt)

target_include_directories(
  tt_headers
  INTERFACE
    $<TARGET_PROPERTY:uv,INTERFACE_INCLUDE_DIRECTORIES>
)

if(WIN32)
  target_sources(
    tt
    PRIVATE
      src/win/console.h
      src/win/pty.c
  )
else()
  target_sources(
    tt
    PRIVATE
      src/unix/pty.c
  )

  target_link_libraries(
    tt_headers
    INTERFACE
      -lutil
  )
endif()

add_test_subdirectory(test)
