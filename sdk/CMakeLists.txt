# Doom (PrBoom) as an emulator-SDK core: one file, doom.core, which runs on
# any firmware with the SDK (esp-cpp/emu-sdk, 1.2: it keeps its zone memory
# in the firmware's scratch block, and plays the box's haptic effects). The
# port's own glue (../port, written for the firmwares' BoxEmu) builds
# unchanged on emu-sdk's compat layer (COMPAT).
#
#   cmake -S sdk -B build-sdk -G Ninja -DEMU_SDK_DIR=<emu-sdk> \
#         -DCMAKE_TOOLCHAIN_FILE=<emu-sdk>/cmake/toolchain-<chip>.cmake
#   cmake --build build-sdk        # -> build-sdk/doom.core
cmake_minimum_required(VERSION 3.20)
project(doom-core C CXX ASM)

if(NOT EMU_SDK_DIR)
  message(FATAL_ERROR "-DEMU_SDK_DIR=<the emu-sdk checkout>")
endif()
include("${EMU_SDK_DIR}/cmake/emu_core.cmake")

set(P "${CMAKE_CURRENT_LIST_DIR}/..")
file(GLOB core_sources "${P}/prboom/*.c")
file(GLOB port_sources "${P}/port/*.cpp")
execute_process(COMMAND git describe --always --dirty --tags WORKING_DIRECTORY "${CMAKE_CURRENT_LIST_DIR}"
                OUTPUT_VARIABLE version OUTPUT_STRIP_TRAILING_WHITESPACE ERROR_QUIET)

emu_sdk_add_core(doom
  VERSION "${version}"
  COMPAT
  SOURCES ${core_sources} ${port_sources} "${CMAKE_CURRENT_LIST_DIR}/doom_core.cpp"
  INCLUDE_DIRS "${P}/port/include" "${P}" "${P}/prboom"
  # (as the firmwares build it)
  DEFINITIONS "DOOM_CORE_VERSION=\"${version}\"" HAVE_CONFIG_H
  # (-include: the core's sources rely on ESP-IDF's headers to bring these)
  OPTIONS -O2 "SHELL:-include stddef.h" "SHELL:-include stdint.h" -Wno-error=address -Wno-error=sizeof-pointer-memaccess -Wno-misleading-indentation
          -Wno-format-overflow -Wno-char-subscripts -Wno-missing-field-initializers
          $<$<COMPILE_LANGUAGE:C>:-std=gnu17> $<$<COMPILE_LANGUAGE:C>:-Wno-discarded-qualifiers>
          $<$<COMPILE_LANGUAGE:C>:-Wno-error=incompatible-pointer-types>
          $<$<COMPILE_LANGUAGE:C>:-Wno-error=compare-distinct-pointer-types>)
