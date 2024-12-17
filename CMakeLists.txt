cmake_minimum_required(VERSION 3.9)
project(CopyToolIpcSln LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Download and configure boost
include(FetchContent)

FetchContent_Declare(
    Boost
    URL https://github.com/boostorg/boost/releases/download/boost-1.84.0/boost-1.84.0.tar.xz
    URL_MD5 893b5203b862eb9bbd08553e24ff146a
    DOWNLOAD_EXTRACT_TIMESTAMP ON
    EXCLUDE_FROM_ALL
)

set(BOOST_INCLUDE_LIBRARIES interprocess)
FetchContent_GetProperties(Boost)

if(NOT Boost_POPULATED)
  FetchContent_Populate(Boost)

  add_subdirectory(${boost_SOURCE_DIR} ${boost_BINARY_DIR})
endif()

add_subdirectory(src)
