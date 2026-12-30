cmake_minimum_required(VERSION 3.13)

include(pico_sdk_import.cmake)

project(main C CXX ASM)
set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON) # clangd


pico_sdk_init()

add_executable(${PROJECT_NAME}
  main.cpp
  src/st7789.cpp)

target_link_libraries(main
  pico_stdlib hardware_spi
)

pico_add_extra_outputs(main)
