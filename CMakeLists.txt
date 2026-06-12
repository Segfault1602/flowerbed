cmake_minimum_required(VERSION 3.26)
cmake_policy(SET CMP0048 NEW)

# Fetch libDaisy
include(FetchContent)
FetchContent_Declare(
  daisy
  # Replace this with the path to libDaisy
  SOURCE_DIR ${CMAKE_CURRENT_LIST_DIR}/../libDaisy
)
FetchContent_MakeAvailable(daisy)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Our project declaration
project(daisy_firmware VERSION 0.0.1)

set(FIRMWARE_NAME ${CMAKE_PROJECT_NAME})

if(TEST_BUILD)
add_subdirectory(tests)
return()
endif()

FetchContent_Declare(
    trice
    GIT_REPOSITORY https://github.com/rokath/trice.git
    GIT_TAG v1.2.4
)
FetchContent_MakeAvailable(trice)

# FetchContent_Declare(
#     cmsis-dsp
#     GIT_REPOSITORY https://github.com/ARM-software/CMSIS-DSP.git
#     GIT_TAG v1.17.0
# )
# set(CMSISCORE ${daisy_SOURCE_DIR}/Drivers/CMSIS_5/Core)
# FetchContent_MakeAvailable(cmsis-dsp)

set(DAISY_STORAGE sram) # other options are "qspi" and "sram"
set(DAISY_GENERATE_BIN TRUE)

# DaisyProject.cmake uses FIRMWARE_NAME and FIRMWARE_SOURCES to create a target
# called ${FIRMWARE_NAME}
include(DaisyProject)

target_include_directories(${FIRMWARE_NAME} PRIVATE src include ${trice_SOURCE_DIR}/src)
target_compile_features(${FIRMWARE_NAME} PUBLIC cxx_std_23)

target_sources(${FIRMWARE_NAME} PRIVATE
    src/main.cpp
    src/delay.cpp
    src/array_math.cpp
    src/trice_glue.cpp
    include/allocator.hpp
    include/audio_buffer.hpp
    include/delay.hpp
    include/delaybank.hpp
    include/fdn.hpp
    include/matrix_math.hpp
    include/parallel_gains.hpp
    include/array_math.hpp
)

target_sources(${FIRMWARE_NAME} PRIVATE
    ${trice_SOURCE_DIR}/src/SEGGER_RTT.c
    ${trice_SOURCE_DIR}/src/trice.c
    ${trice_SOURCE_DIR}/src/trice8.c
    ${trice_SOURCE_DIR}/src/trice16.c
    ${trice_SOURCE_DIR}/src/trice32.c
    ${trice_SOURCE_DIR}/src/trice64.c
    ${trice_SOURCE_DIR}/src/triceX0.c
    ${trice_SOURCE_DIR}/src/triceStackBuffer.c
)

target_link_libraries(${FIRMWARE_NAME} PRIVATE CMSISDSP)

find_program(TRICE_EXECUTABLE trice REQUIRED)
add_custom_target(trice_insert ALL
    COMMAND ${TRICE_EXECUTABLE} insert
        -src ${CMAKE_CURRENT_SOURCE_DIR}/src
        -src ${CMAKE_CURRENT_SOURCE_DIR}/include
        -til ${CMAKE_CURRENT_SOURCE_DIR}/trice/til.json
        -li  ${CMAKE_CURRENT_SOURCE_DIR}/trice/li.json
    BYPRODUCTS
        ${CMAKE_CURRENT_SOURCE_DIR}/trice/til.json
        ${CMAKE_CURRENT_SOURCE_DIR}/trice/li.json
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
    COMMENT "trice insert: assigning IDs to bare TRice() calls"
    VERBATIM
)
add_dependencies(${FIRMWARE_NAME} trice_insert)

set_target_properties(
  ${FIRMWARE_NAME}
  PROPERTIES CXX_STANDARD 23
             CXX_STANDARD_REQUIRED YES
             CXX_EXTENSIONS YES)
