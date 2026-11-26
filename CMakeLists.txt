cmake_minimum_required(VERSION 3.20)
project(RobloxEngine VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(BUILD_TESTS "Build unit tests" ON)
option(BUILD_STUDIO "Build Studio app" OFF)

include(FetchContent)

# pugixml for XML serialization
FetchContent_Declare(
  pugixml
  GIT_REPOSITORY https://github.com/zeux/pugixml.git
  GIT_TAG v1.14
)
FetchContent_MakeAvailable(pugixml)

# LZ4
FetchContent_Declare(
  lz4
  GIT_REPOSITORY https://github.com/lz4/lz4.git
  GIT_TAG v1.9.4
  SOURCE_SUBDIR build/cmake
)
FetchContent_MakeAvailable(lz4)

add_library(EngineCore
  EngineCore/src/Vector3.cpp
  EngineCore/src/CFrame.cpp
  EngineCore/src/Color3.cpp
  EngineCore/src/UDim.cpp
  EngineCore/src/Instance.cpp
  EngineCore/src/Reflection.cpp
  EngineCore/src/SerializationXml.cpp
)
target_include_directories(EngineCore PUBLIC EngineCore/include)
target_link_libraries(EngineCore PUBLIC pugixml)

if(BUILD_TESTS)
  enable_testing()
  add_subdirectory(tests)
endif()
if(BUILD_STUDIO)
  add_subdirectory(StudioApp)
endif()
