cmake_minimum_required(VERSION 3.10)
project("The Vanillang Project" LANGUAGES CXX)

list(APPEND CMAKE_MODULE_PATH "${PROJECT_SOURCE_DIR}/cmake")
include(cxx_standard)
include(compile_options)
include(compile_commands)

enable_testing()

add_subdirectory(compiler)