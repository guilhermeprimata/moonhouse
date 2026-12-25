cmake_minimum_required(VERSION 3.20)
project(moonhouse C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

option(MHS_BUILD_TESTS "Build unit tests" ON)
option(MHS_BUILD_TOOLS "Build offline render and verification tools" ON)
option(MHS_ENABLE_SANITIZERS "Enable ASan + UBSan (Linux GCC/Clang)" OFF)
option(MHS_BUILD_WEB "Build Emscripten WebAssembly module" OFF)

if (CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
    add_compile_options(-Wall -Wextra -Werror)
    if (MHS_ENABLE_SANITIZERS)
        add_compile_options(-fsanitize=address,undefined -fno-omit-frame-pointer)
        add_link_options(-fsanitize=address,undefined)
    endif()
endif()

file(GLOB_RECURSE MHS_CORE_SOURCES
    "${CMAKE_CURRENT_SOURCE_DIR}/core/*.c"
)

add_library(mhs_core STATIC ${MHS_CORE_SOURCES})
target_include_directories(mhs_core PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/core/include"
)
if (UNIX AND NOT EMSCRIPTEN)
    target_link_libraries(mhs_core PUBLIC m)
endif()

if (MHS_BUILD_TESTS AND NOT EMSCRIPTEN)
    enable_testing()
    add_library(mhs_hal_test STATIC
        "${CMAKE_CURRENT_SOURCE_DIR}/platform/test/mhs_hal_test.c"
    )
    target_include_directories(mhs_hal_test PUBLIC
        "${CMAKE_CURRENT_SOURCE_DIR}/hal"
        "${CMAKE_CURRENT_SOURCE_DIR}/core/include"
    )

    function(mhs_add_test name src)
        add_executable(${name} "${CMAKE_CURRENT_SOURCE_DIR}/${src}")
        target_include_directories(${name} PRIVATE
            "${CMAKE_CURRENT_SOURCE_DIR}/third_party/mhs_test"
            "${CMAKE_CURRENT_SOURCE_DIR}/hal"
        )
        target_link_libraries(${name} PRIVATE mhs_core mhs_hal_test)
        if (UNIX AND NOT APPLE)
            target_link_libraries(${name} PRIVATE m)
        endif()
        add_test(NAME ${name} COMMAND ${name})
    endfunction()

    mhs_add_test(test_moonhouse_core tests/unit/test_moonhouse_core.c)
endif()

if (MHS_BUILD_TOOLS AND NOT EMSCRIPTEN)
    add_executable(mhs_verify "${CMAKE_CURRENT_SOURCE_DIR}/tools/verify_suite/mhs_verify.c")
    target_link_libraries(mhs_verify PRIVATE mhs_core)
    if (UNIX AND NOT APPLE)
        target_link_libraries(mhs_verify PRIVATE m)
    endif()
    set_target_properties(mhs_verify PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/tools")
endif()

if (EMSCRIPTEN OR MHS_BUILD_WEB)
    add_executable(moonhouse_web "${CMAKE_CURRENT_SOURCE_DIR}/platform/web/main_web.c")
    target_include_directories(moonhouse_web PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/hal")
    target_link_libraries(moonhouse_web PRIVATE mhs_core)
    set_target_properties(moonhouse_web PROPERTIES OUTPUT_NAME "moonhouse" SUFFIX ".js")
    target_link_options(moonhouse_web PRIVATE
        "-sMODULARIZE=1"
        "-sEXPORT_NAME=MoonHouseModule"
        "-sALLOW_MEMORY_GROWTH=1"
        "-sEXPORTED_FUNCTIONS=['_malloc','_free','_mhs_web_init','_mhs_web_process','_mhs_web_service','_mhs_web_render','_mhs_web_fb_rgba','_mhs_web_button','_mhs_web_key','_mhs_web_encoder','_mhs_web_btn_led','_mhs_web_key_led']"
        "-sEXPORTED_RUNTIME_METHODS=['HEAPF32','HEAPU8']"
    )
endif()
