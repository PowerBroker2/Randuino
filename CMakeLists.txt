cmake_minimum_required(VERSION 3.14)
project(Randuino LANGUAGES CXX)

add_library(randuino src/Seed.cpp)
target_compile_features(randuino PUBLIC cxx_std_11)
target_include_directories(randuino PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/src)

set(RANDUINO_EIGEN_INCLUDE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../Bolder_Flight_Systems_Eigen/src"
    CACHE PATH "Directory containing the Bolder Flight Systems eigen.h header")
target_include_directories(randuino INTERFACE "${RANDUINO_EIGEN_INCLUDE_DIR}")

if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
  include(CTest)
  if(BUILD_TESTING)
    add_executable(randuino_test tests/randuino_test.cpp)
    target_link_libraries(randuino_test PRIVATE randuino)
    add_test(NAME randuino_regression COMMAND randuino_test)
  endif()
endif()
