cmake_minimum_required(VERSION 3.16)

if(NOT DEFINED CMAKE_TOOLCHAIN_FILE)
  if(DEFINED ENV{VITASDK})
    set(CMAKE_TOOLCHAIN_FILE "$ENV{VITASDK}/share/vita.toolchain.cmake" CACHE PATH "toolchain file")
  else()
    message(FATAL_ERROR "Please define VITASDK to point to your SDK path!")
  endif()
endif()

project(nocammic C)
include("${VITASDK}/share/vita.cmake" REQUIRED)

if(NOT EXISTS "${CMAKE_SOURCE_DIR}/src/nids.h")
  message(FATAL_ERROR "src/nids.h missing: run tools/gen_nids.py <vita-headers>/db/360 src/nids.h")
endif()

set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wl,-q -Wall -O2 -std=gnu11 -nostdlib")

add_executable(nocammic src/main.c)
target_link_libraries(nocammic taihen_stub SceLibKernel_stub)
set_target_properties(nocammic PROPERTIES LINK_FLAGS "-nostartfiles")

vita_create_self(nocammic.suprx nocammic CONFIG exports.yml UNSAFE)
