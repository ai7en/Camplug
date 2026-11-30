cmake_minimum_required(VERSION 3.16)

if(NOT DEFINED CMAKE_TOOLCHAIN_FILE)
  if(DEFINED ENV{VITASDK})
    set(CMAKE_TOOLCHAIN_FILE "$ENV{VITASDK}/share/vita.toolchain.cmake" CACHE PATH "toolchain file")
  else()
    message(FATAL_ERROR "Please define VITASDK to point to your SDK path!")
  endif()
endif()

project(nocammic_k C)
include("${VITASDK}/share/vita.cmake" REQUIRED)

set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -Wl,-q -Wall -O2 -std=gnu11 -nostdlib")

add_executable(nocammic_k src/main.c)
target_link_libraries(nocammic_k taihenForKernel_stub SceModulemgrForKernel_stub)
set_target_properties(nocammic_k PROPERTIES LINK_FLAGS "-nostartfiles")

vita_create_self(nocammic_k.skprx nocammic_k CONFIG exports.yml UNSAFE)
