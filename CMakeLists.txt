cmake_minimum_required(VERSION 3.15)
project(hbcli CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


include(FetchContent)

FetchContent_Declare(
  fmt
  GIT_REPOSITORY https://github.com/fmtlib/fmt
  GIT_TAG       12.2.1) 

FetchContent_Declare(
    tomlplusplus
    GIT_REPOSITORY https://github.com/marzer/tomlplusplus.git
    GIT_TAG v3.5.1
)

FetchContent_MakeAvailable(fmt tomlplusplus)

add_executable(main 
    src/main.cpp 
    src/mouse.cpp
    src/devices/hm47.cpp
    src/hid.cpp
)

target_include_directories(main PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)

find_package(PkgConfig REQUIRED)
pkg_check_modules(HIDAPI REQUIRED IMPORTED_TARGET hidapi-hidraw)

target_link_libraries(main PRIVATE PkgConfig::HIDAPI fmt::fmt tomlplusplus::tomlplusplus)

