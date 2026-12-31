cmake_minimum_required(VERSION 3.16)

if(NOT DEFINED CMAKE_TOOLCHAIN_FILE)
  if(DEFINED ENV{VITASDK})
    set(CMAKE_TOOLCHAIN_FILE "$ENV{VITASDK}/share/vita.toolchain.cmake" CACHE PATH "toolchain file")
  else()
    message(FATAL_ERROR "Please define VITASDK to point to your SDK path")
  endif()
endif()

project(magentacharge C)
include("${VITASDK}/share/vita.cmake" REQUIRED)

add_executable(magentacharge main.c)
target_compile_options(magentacharge PRIVATE -Wall -O2 -fno-builtin -D__VITA_KERNEL__)
target_link_options(magentacharge PRIVATE -Wl,-q -nostdlib)
target_link_libraries(magentacharge
  taihenModuleUtils_stub
  ScePowerForDriver_stub
  SceGpioForDriver_stub
  SceSysconForDriver_stub
  SceThreadmgrForDriver_stub
  gcc
)

vita_create_self(magentacharge.skprx magentacharge CONFIG ${CMAKE_SOURCE_DIR}/magentacharge.yml UNSAFE)
