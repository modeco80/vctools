cmake_minimum_required(VERSION 3.10..4.69)

# Prohibit in-source tree builds.
if(" ${CMAKE_SOURCE_DIR}" STREQUAL " ${CMAKE_BINARY_DIR}")
    message(FATAL_ERROR "In-source builds are strictly prohibited.")
endif()

project(vctools
        VERSION 0.1.0
        LANGUAGES C CXX
        )

list(APPEND CMAKE_MODULE_PATH "${PROJECT_SOURCE_DIR}/cmake")
include(vcPolicies)
include(vcProjectFuncs)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED TRUE)

# Third party dependencies
add_subdirectory(third_party/mcolib)
# libraries
add_subdirectory(src/core)
add_subdirectory(src/archive)

add_subdirectory(src/tools)

