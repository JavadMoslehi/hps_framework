# ============================================================
# HPS Framework - Root CMake Configuration
# ============================================================
cmake_minimum_required(VERSION 3.21)

project(HPS VERSION 0.1.0 DESCRIPTION "High-Performance and Safe C Framework" LANGUAGES C)

# --- Language modes ----------------------------------------------------------
set(HPS_C_STANDARD "90" CACHE STRING "C standard for HPS verification")
set_property(CACHE HPS_C_STANDARD PROPERTY STRINGS 90 99 11 17 23)
set(HPS_SUPPORTED_C_STANDARDS 90 99 11 17 23)
if(NOT HPS_C_STANDARD IN_LIST HPS_SUPPORTED_C_STANDARDS)
    message(FATAL_ERROR "HPS: Unsupported C standard: ${HPS_C_STANDARD}")
endif()
set(CMAKE_C_STANDARD ${HPS_C_STANDARD})
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# --- Build policies ----------------------------------------------------------
include(cmake/modules/HPSCompilerFeatures.cmake)
include(cmake/modules/HPSCompilerWarnings.cmake)
include(cmake/modules/HPSBuildProfiles.cmake)

message(STATUS "HPS: C standard = C${HPS_C_STANDARD}")
message(STATUS "HPS: Compiler = ${CMAKE_C_COMPILER_ID} ${CMAKE_C_COMPILER_VERSION}")

# --- Public interface --------------------------------------------------------
add_library(hps_base INTERFACE)
add_library(HPS::base ALIAS hps_base)
target_include_directories(hps_base INTERFACE
        $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
)

# Memory Core: keep the hosted library and freestanding audit in sync.
# Every new Memory Core .c file must be added to this single manifest.
set(HPS_MEMORY_SOURCES
        src/memory/region.c
        src/memory/alignment.c
        src/memory/allocator.c
        src/memory/operations.c)
foreach(HPS_MEMORY_SOURCE IN LISTS HPS_MEMORY_SOURCES)
    if(NOT EXISTS "${PROJECT_SOURCE_DIR}/${HPS_MEMORY_SOURCE}")
        message(FATAL_ERROR
                "HPS: Missing Memory Core source: ${HPS_MEMORY_SOURCE}")
    endif()
endforeach()

add_library(hps_memory STATIC ${HPS_MEMORY_SOURCES})
add_library(HPS::memory ALIAS hps_memory)
target_link_libraries(hps_memory PUBLIC HPS::base)
set_target_properties(hps_memory PROPERTIES
        C_STANDARD ${HPS_C_STANDARD}
        C_STANDARD_REQUIRED ON
        C_EXTENSIONS OFF)
hps_enable_strict_warnings(hps_memory)
hps_apply_build_profile(hps_memory)

# Borrowed Bytes Core is independent of the Memory allocator and of libc.
# Keep the production and freestanding targets backed by one source manifest.
set(HPS_BYTES_SOURCES
        src/bytes/view.c
        src/bytes/mutable_view.c
        src/bytes/cursor.c
        src/bytes/buffer.c)
foreach(HPS_BYTES_SOURCE IN LISTS HPS_BYTES_SOURCES)
    if(NOT EXISTS "${PROJECT_SOURCE_DIR}/${HPS_BYTES_SOURCE}")
        message(FATAL_ERROR
                "HPS: Missing Bytes Core source: ${HPS_BYTES_SOURCE}")
    endif()
endforeach()

add_library(hps_bytes STATIC ${HPS_BYTES_SOURCES})
add_library(HPS::bytes ALIAS hps_bytes)
target_link_libraries(hps_bytes PUBLIC HPS::base HPS::memory)
set_target_properties(hps_bytes PROPERTIES
        C_STANDARD ${HPS_C_STANDARD}
        C_STANDARD_REQUIRED ON
        C_EXTENSIONS OFF)
hps_enable_strict_warnings(hps_bytes)
hps_apply_build_profile(hps_bytes)

# StringView borrows char sequences without assuming NUL termination.
add_library(hps_string STATIC src/string/view.c)
add_library(HPS::string ALIAS hps_string)
target_link_libraries(hps_string PUBLIC HPS::base)
set_target_properties(hps_string PROPERTIES
        C_STANDARD ${HPS_C_STANDARD} C_STANDARD_REQUIRED ON C_EXTENSIONS OFF)
hps_enable_strict_warnings(hps_string)
hps_apply_build_profile(hps_string)

# Cstr owns no storage; it enforces a NUL-terminated logical prefix.
add_library(hps_cstr STATIC src/cstr/buffer.c)
add_library(HPS::cstr ALIAS hps_cstr)
target_link_libraries(hps_cstr PUBLIC HPS::string HPS::memory)
set_target_properties(hps_cstr PROPERTIES
        C_STANDARD ${HPS_C_STANDARD} C_STANDARD_REQUIRED ON C_EXTENSIONS OFF)
hps_enable_strict_warnings(hps_cstr)
hps_apply_build_profile(hps_cstr)

# Protocol-friendly octet/hex representation with explicit CHAR_BIT policy.
add_library(hps_codec STATIC src/codec/hex.c)
add_library(HPS::codec ALIAS hps_codec)
target_link_libraries(hps_codec PUBLIC HPS::bytes)
set_target_properties(hps_codec PROPERTIES
        C_STANDARD ${HPS_C_STANDARD} C_STANDARD_REQUIRED ON C_EXTENSIONS OFF)
hps_enable_strict_warnings(hps_codec)
hps_apply_build_profile(hps_codec)

# The ACTUAL production libraries must be compiled as freestanding units.
# Auditing only a separate -ffreestanding probe is not sufficient: an
# optimized hosted build may otherwise synthesize libc calls or builtins.
# Use consistent flags for both production code and the independent gates.
if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
    foreach(HPS_FREESTANDING_LIBRARY IN ITEMS
            hps_memory hps_bytes hps_string hps_cstr hps_codec)
        target_compile_options(${HPS_FREESTANDING_LIBRARY} PRIVATE
                -ffreestanding -fno-builtin)
    endforeach()
endif()

# Freestanding Core compile probe: part of the default build for every
# standard/compiler preset. OBJECT avoids linking to a hosted startup or libc.
# A successful object build is only the first no-libc check; target-specific
# undefined-symbol and final-link audits are separate future requirements.
if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
    add_library(hps_freestanding_probe OBJECT
            tests/portability/test_freestanding.c)
    target_link_libraries(hps_freestanding_probe PRIVATE HPS::base)
    target_compile_options(hps_freestanding_probe PRIVATE
            -ffreestanding -fno-builtin)
    # Do not rely on a non-standard stdint.h in strict C90 mode.
    # C90 must exercise the explicitly constrained integer fallback.
    if(HPS_C_STANDARD STREQUAL "90")
        target_compile_definitions(hps_freestanding_probe PRIVATE
                HPS_LEGACY_NO_STDINT=1)
    endif()
    set_target_properties(hps_freestanding_probe PROPERTIES
            C_STANDARD ${HPS_C_STANDARD}
            C_STANDARD_REQUIRED ON
            C_EXTENSIONS OFF)
    hps_enable_strict_warnings(hps_freestanding_probe)

    # Compile actual Memory Core sources independently of any hosted test
    # executable or sanitizer runtime, then inspect their unresolved symbols.
    add_library(hps_memory_freestanding OBJECT ${HPS_MEMORY_SOURCES})
    target_link_libraries(hps_memory_freestanding PRIVATE HPS::base)
    target_compile_options(hps_memory_freestanding PRIVATE
            -ffreestanding -fno-builtin -O2)
    if(HPS_C_STANDARD STREQUAL "90")
        target_compile_definitions(hps_memory_freestanding PRIVATE
                HPS_LEGACY_NO_STDINT=1)
    endif()
    set_target_properties(hps_memory_freestanding PROPERTIES
            C_STANDARD ${HPS_C_STANDARD}
            C_STANDARD_REQUIRED ON
            C_EXTENSIONS OFF)
    hps_enable_strict_warnings(hps_memory_freestanding)

    # Compile Bytes Core independently to detect hidden libc/runtime calls.
    add_library(hps_bytes_freestanding OBJECT ${HPS_BYTES_SOURCES})
    target_link_libraries(hps_bytes_freestanding PRIVATE HPS::base)
    target_compile_options(hps_bytes_freestanding PRIVATE
            -ffreestanding -fno-builtin -O2)
    if(HPS_C_STANDARD STREQUAL "90")
        target_compile_definitions(hps_bytes_freestanding PRIVATE
                HPS_LEGACY_NO_STDINT=1)
    endif()
    set_target_properties(hps_bytes_freestanding PROPERTIES
            C_STANDARD ${HPS_C_STANDARD}
            C_STANDARD_REQUIRED ON
            C_EXTENSIONS OFF)
    hps_enable_strict_warnings(hps_bytes_freestanding)

    # Cross-package freestanding proof: an HPS call is allowed ONLY when the
    # corresponding hps_* symbol is defined within this complete object set.
    # The checker rejects implicit memcpy/memmove/memset and compiler helpers.
    add_library(hps_text_codec_freestanding OBJECT
            src/string/view.c src/cstr/buffer.c src/codec/hex.c)
    target_link_libraries(hps_text_codec_freestanding PRIVATE
            HPS::base)
    target_compile_options(hps_text_codec_freestanding PRIVATE
            -ffreestanding -fno-builtin -O2)
    if(HPS_C_STANDARD STREQUAL "90")
        target_compile_definitions(hps_text_codec_freestanding PRIVATE
                HPS_LEGACY_NO_STDINT=1)
    endif()
    set_target_properties(hps_text_codec_freestanding PROPERTIES
            C_STANDARD ${HPS_C_STANDARD}
            C_STANDARD_REQUIRED ON C_EXTENSIONS OFF)
    hps_enable_strict_warnings(hps_text_codec_freestanding)
endif()

# --- Testing -----------------------------------------------------------------
include(CTest)
if(BUILD_TESTING)
    enable_language(CXX)
    set(HPS_CXX_STANDARD "98" CACHE STRING "C++ standard for HPS interoperability verification")
    set_property(CACHE HPS_CXX_STANDARD PROPERTY STRINGS 98 11 14 17 20 23)
    set(HPS_SUPPORTED_CXX_STANDARDS 98 11 14 17 20 23)
    if(NOT HPS_CXX_STANDARD IN_LIST HPS_SUPPORTED_CXX_STANDARDS)
        message(FATAL_ERROR "HPS: Unsupported C++ standard: ${HPS_CXX_STANDARD}")
    endif()
    message(STATUS "HPS: C++ verification standard = C++${HPS_CXX_STANDARD}")
    find_package(Python3 REQUIRED COMPONENTS Interpreter)

    # NC-001: reject non-conforming public tags, typedefs and macros.
    # Structural checks complement (but do not replace) compiler/ABI review.
    add_test(NAME hps_public_naming
            COMMAND ${Python3_EXECUTABLE}
            ${PROJECT_SOURCE_DIR}/tools/check_public_naming.py
            --include ${PROJECT_SOURCE_DIR}/include/hps)

    # The freestanding object must not reference libc, a compiler runtime,
    # or any other external symbol. An object-only compile is insufficient:
    # the compiler may silently emit calls to memcpy or runtime helpers.
    # Use the target toolchain's nm; do not inspect hosted CTest executables.
    if(TARGET hps_freestanding_probe)
        if(NOT CMAKE_NM OR NOT EXISTS "${CMAKE_NM}")
            message(FATAL_ERROR
                    "HPS: CMAKE_NM is required for the freestanding symbol gate")
        endif()
        add_test(NAME hps_no_libc_checker_selftest
                COMMAND ${Python3_EXECUTABLE}
                ${PROJECT_SOURCE_DIR}/tools/check_no_libc_symbols.py
                --self-test)
        add_test(NAME hps_freestanding_no_external_symbols
                COMMAND ${Python3_EXECUTABLE}
                ${PROJECT_SOURCE_DIR}/tools/check_no_libc_symbols.py
                --nm ${CMAKE_NM}
                --object $<TARGET_OBJECTS:hps_freestanding_probe>)
        add_test(NAME hps_memory_no_external_symbols
                COMMAND ${Python3_EXECUTABLE}
                ${PROJECT_SOURCE_DIR}/tools/check_no_libc_symbols.py
                --nm ${CMAKE_NM}
                --objects $<TARGET_OBJECTS:hps_memory_freestanding>
                COMMAND_EXPAND_LISTS)
        add_test(NAME hps_bytes_no_external_symbols
                COMMAND ${Python3_EXECUTABLE}
                ${PROJECT_SOURCE_DIR}/tools/check_no_libc_symbols.py
                --group
                --nm ${CMAKE_NM}
                --objects $<TARGET_OBJECTS:hps_bytes_freestanding>
                $<TARGET_OBJECTS:hps_memory_freestanding>
                COMMAND_EXPAND_LISTS)
        add_test(NAME hps_text_codec_no_external_symbols
                COMMAND ${Python3_EXECUTABLE}
                ${PROJECT_SOURCE_DIR}/tools/check_no_libc_symbols.py
                --group
                --nm ${CMAKE_NM}
                --objects $<TARGET_OBJECTS:hps_text_codec_freestanding>
                $<TARGET_OBJECTS:hps_bytes_freestanding>
                $<TARGET_OBJECTS:hps_memory_freestanding>
                COMMAND_EXPAND_LISTS)
    endif()


    # --------------------------------------------------------
    # HPS Base Internal Header Access Verification
    #
    # Direct inclusion must fail with the expected error.
    # Public inclusion must succeed without leaking
    # HPS_BASE_INSIDE into the consuming translation unit.
    # --------------------------------------------------------

    foreach(HPS_ACCESS_MODE IN ITEMS direct public)

        add_test(
                NAME hps_internal_header_c_${HPS_ACCESS_MODE}
                COMMAND
                ${Python3_EXECUTABLE}
                ${PROJECT_SOURCE_DIR}/tools/test_internal_header_access.py
                --compiler ${CMAKE_C_COMPILER}
                --language c
                --mode ${HPS_ACCESS_MODE}
                --include ${PROJECT_SOURCE_DIR}/include
        )

        add_test(
                NAME hps_internal_header_cpp_${HPS_ACCESS_MODE}
                COMMAND
                ${Python3_EXECUTABLE}
                ${PROJECT_SOURCE_DIR}/tools/test_internal_header_access.py
                --compiler ${CMAKE_CXX_COMPILER}
                --language cpp
                --mode ${HPS_ACCESS_MODE}
                --include ${PROJECT_SOURCE_DIR}/include
        )

    endforeach()


    # C test targets share strict language and build-profile policies.
    function(hps_add_c_test target test_name source)
        if(NOT EXISTS "${PROJECT_SOURCE_DIR}/${source}")
            message(FATAL_ERROR "HPS: Missing C test source: ${source}")
        endif()
        add_executable(${target} ${source})
        target_link_libraries(${target} PRIVATE HPS::base)
        set_target_properties(${target} PROPERTIES
                C_STANDARD ${HPS_C_STANDARD}
                C_STANDARD_REQUIRED ON
                C_EXTENSIONS OFF
        )
        hps_enable_strict_warnings(${target})
        hps_apply_build_profile(${target})
        add_test(NAME ${test_name} COMMAND ${target})
    endfunction()

    # C++ test targets share strict language and build-profile policies.
    function(hps_add_cpp_test target test_name source)
        if(NOT EXISTS "${PROJECT_SOURCE_DIR}/${source}")
            message(FATAL_ERROR "HPS: Missing C++ test source: ${source}")
        endif()
        add_executable(${target} ${source})
        target_link_libraries(${target} PRIVATE HPS::base)
        set_target_properties(${target} PROPERTIES
                CXX_STANDARD ${HPS_CXX_STANDARD}
                CXX_STANDARD_REQUIRED ON
                CXX_EXTENSIONS OFF
        )
        target_compile_options(${target} PRIVATE
                -Wall -Wextra -Wpedantic -pedantic-errors -Werror
        )
        hps_apply_build_profile(${target})
        add_test(NAME ${test_name} COMMAND ${target})
    endfunction()

    # C portability and base tests.
    hps_add_c_test(hps_test_c89 hps_portability_c89
            tests/portability/test_c89.c)
    hps_add_c_test(hps_test_language_standard hps_language_standard
            tests/portability/test_language_standard.c)
    target_compile_definitions(hps_test_language_standard PRIVATE
            HPS_EXPECTED_C_STANDARD=${HPS_C_STANDARD}
    )
    if(HPS_C_STANDARD STREQUAL "23" AND CMAKE_C_COMPILER_ID STREQUAL "GNU")
        target_compile_definitions(hps_test_language_standard PRIVATE HPS_ALLOW_C23_DRAFT=1)
        message(STATUS "HPS: GCC C23 verification permits draft C2x")
    endif()
    hps_add_c_test(hps_test_base_language hps_base_language
            tests/unit/base/test_language.c)
    target_compile_definitions(hps_test_base_language PRIVATE
            HPS_EXPECTED_C_STANDARD=${HPS_C_STANDARD}
    )
    hps_add_c_test(hps_test_static_assert hps_static_assert
            tests/unit/base/test_static_assert.c)
    hps_add_c_test(hps_test_types hps_types
            tests/unit/base/test_types.c)
    hps_add_c_test(hps_test_memory_region hps_memory_region
            tests/unit/memory/test_region.c)
    target_link_libraries(hps_test_memory_region PRIVATE HPS::memory)
    hps_add_c_test(hps_test_memory_alignment hps_memory_alignment
            tests/unit/memory/test_alignment.c)
    target_link_libraries(hps_test_memory_alignment PRIVATE HPS::memory)
    hps_add_c_test(hps_test_memory_allocator hps_memory_allocator
            tests/unit/memory/test_allocator.c)
    target_link_libraries(hps_test_memory_allocator PRIVATE HPS::memory)
    hps_add_c_test(hps_test_memory_operations hps_memory_operations
            tests/unit/memory/test_operations.c)
    target_link_libraries(hps_test_memory_operations PRIVATE HPS::memory)
    hps_add_c_test(hps_test_memory_move_property hps_memory_move_property
            tests/property/test_memory_move.c)
    target_link_libraries(hps_test_memory_move_property PRIVATE HPS::memory)

    # ByteView: no allocation, overflow-safe slicing, read-only borrowing.
    hps_add_c_test(hps_test_byte_view hps_byte_view
            tests/unit/bytes/test_view.c)
    target_link_libraries(hps_test_byte_view PRIVATE HPS::bytes)
    hps_add_c_test(hps_test_mutable_byte_view hps_mutable_byte_view
            tests/unit/bytes/test_mutable_view.c)
    target_link_libraries(hps_test_mutable_byte_view PRIVATE HPS::bytes)
    hps_add_c_test(hps_test_byte_cursor hps_byte_cursor
            tests/unit/bytes/test_cursor.c)
    target_link_libraries(hps_test_byte_cursor PRIVATE HPS::bytes)
    hps_add_c_test(hps_test_byte_buffer hps_byte_buffer
            tests/unit/bytes/test_buffer.c)
    target_link_libraries(hps_test_byte_buffer PRIVATE HPS::bytes)

    hps_add_c_test(hps_test_string_view hps_string_view
            tests/unit/string/test_view.c)
    target_link_libraries(hps_test_string_view PRIVATE HPS::string)
    hps_add_c_test(hps_test_cstr_buffer hps_cstr_buffer
            tests/unit/cstr/test_buffer.c)
    target_link_libraries(hps_test_cstr_buffer PRIVATE HPS::cstr)
    hps_add_c_test(hps_test_hex_codec hps_hex_codec
            tests/unit/codec/test_hex.c)
    target_link_libraries(hps_test_hex_codec PRIVATE HPS::codec)

    hps_add_c_test(hps_test_shared_ranges hps_shared_ranges
            tests/integration/test_shared_ranges.c)
    target_link_libraries(hps_test_shared_ranges PRIVATE HPS::bytes HPS::cstr)

    # Compile and run public typedef/tag/function-pointer contract tests.
    hps_add_c_test(hps_test_public_naming hps_public_naming_c
            tests/contract/test_public_naming.c)

    # Verify Hosted/Freestanding environment detection in the currently
    # configured C dialect. hps_add_c_test must be defined before use.
    # The dedicated hps_freestanding_probe (above) separately compiles
    # with -ffreestanding; this executable is a hosted CTest test.
    hps_add_c_test(hps_test_environment hps_environment
            tests/unit/base/test_environment.c)

    # Test-only C library and C++ consumer verify cross-language linkage.
    add_library(hps_test_c_api STATIC tests/interop/c_api.c)
    target_link_libraries(hps_test_c_api PUBLIC HPS::base)
    set_target_properties(hps_test_c_api PROPERTIES
            C_STANDARD ${HPS_C_STANDARD}
            C_STANDARD_REQUIRED ON
            C_EXTENSIONS OFF
    )
    hps_enable_strict_warnings(hps_test_c_api)
    hps_apply_build_profile(hps_test_c_api)

    hps_add_cpp_test(hps_test_cpp_linkage hps_cpp_linkage
            tests/interop/test_cpp_linkage.cpp)
    target_link_libraries(hps_test_cpp_linkage PRIVATE hps_test_c_api)
    target_compile_definitions(hps_test_cpp_linkage PRIVATE
            HPS_EXPECTED_CXX_STANDARD=${HPS_CXX_STANDARD}
    )
    hps_add_cpp_test(hps_test_cpp_standard hps_cpp_standard
            tests/interop/test_cpp_standard.cpp)
    target_compile_definitions(hps_test_cpp_standard PRIVATE
            HPS_EXPECTED_CXX_STANDARD=${HPS_CXX_STANDARD}
    )
    hps_add_cpp_test(hps_test_cpp_types hps_cpp_types
            tests/interop/test_cpp_types.cpp)
    hps_add_cpp_test(hps_test_cpp_memory hps_cpp_memory
            tests/interop/test_cpp_memory.cpp)
    target_link_libraries(hps_test_cpp_memory PRIVATE HPS::memory)
    hps_add_cpp_test(hps_test_cpp_allocator hps_cpp_allocator
            tests/interop/test_cpp_allocator.cpp)
    target_link_libraries(hps_test_cpp_allocator PRIVATE HPS::memory)
    hps_add_cpp_test(hps_test_cpp_public_naming hps_public_naming_cpp
            tests/interop/test_cpp_public_naming.cpp)
    hps_add_cpp_test(hps_test_cpp_byte_view hps_cpp_byte_view
            tests/interop/test_cpp_byte_view.cpp)
    target_link_libraries(hps_test_cpp_byte_view PRIVATE HPS::bytes)
    hps_add_cpp_test(hps_test_cpp_mutable_byte_view hps_cpp_mutable_byte_view
            tests/interop/test_cpp_mutable_byte_view.cpp)
    target_link_libraries(hps_test_cpp_mutable_byte_view PRIVATE HPS::bytes)
    hps_add_cpp_test(hps_test_cpp_byte_cursor hps_cpp_byte_cursor
            tests/interop/test_cpp_byte_cursor.cpp)
    target_link_libraries(hps_test_cpp_byte_cursor PRIVATE HPS::bytes)
    hps_add_cpp_test(hps_test_cpp_buffers hps_cpp_buffers
            tests/interop/test_cpp_buffers.cpp)
    target_link_libraries(hps_test_cpp_buffers PRIVATE HPS::cstr HPS::codec)

    # Intentional compile failures, verified by Python harnesses.
    add_test(NAME hps_language_negative COMMAND
            ${Python3_EXECUTABLE}
            ${PROJECT_SOURCE_DIR}/tools/test_language_negative.py
            ${CMAKE_C_COMPILER}
            ${PROJECT_SOURCE_DIR}/tests/portability/test_language_standard.c
    )
    foreach(lang IN ITEMS c cpp)
        if(lang STREQUAL "c")
            set(compiler "${CMAKE_C_COMPILER}")
        else()
            set(compiler "${CMAKE_CXX_COMPILER}")
        endif()
        add_test(NAME hps_static_assert_negative_${lang} COMMAND
                ${Python3_EXECUTABLE}
                ${PROJECT_SOURCE_DIR}/tools/test_static_assert_negative.py
                --compiler ${compiler}
                --language ${lang}
                --source ${PROJECT_SOURCE_DIR}/tests/portability/test_static_assert_negative.c
                --include ${PROJECT_SOURCE_DIR}/include
        )
    endforeach()

    # Intentional double-free verified by compiler-specific analyzer.
    if(CMAKE_C_COMPILER_ID STREQUAL "GNU")
        set(analyzer "gcc")
        set(analyzer_test "hps_gcc_analyzer_selfcheck")
    elseif(CMAKE_C_COMPILER_ID STREQUAL "Clang")
        set(analyzer "clang")
        set(analyzer_test "hps_clang_analyzer_selfcheck")
    endif()
    if(DEFINED analyzer)
        add_test(NAME ${analyzer_test} COMMAND
                ${Python3_EXECUTABLE}
                ${PROJECT_SOURCE_DIR}/tools/test_static_analyzer.py
                --compiler ${CMAKE_C_COMPILER}
                --analyzer ${analyzer}
                --source ${PROJECT_SOURCE_DIR}/tests/static_analysis/test_double_free.c
        )
    endif()

    # Runtime sanitizer self-tests exist only for SANITIZED builds.
    if(HPS_BUILD_PROFILE STREQUAL "SANITIZED")
        add_executable(hps_test_asan_selfcheck tests/sanitizers/test_asan_use_after_free.c)
        hps_enable_strict_warnings(hps_test_asan_selfcheck)
        hps_apply_build_profile(hps_test_asan_selfcheck)
        add_test(NAME hps_asan_selfcheck COMMAND
                ${Python3_EXECUTABLE}
                ${PROJECT_SOURCE_DIR}/tools/test_sanitizer_diagnostic.py
                --sanitizer asan
                --executable $<TARGET_FILE:hps_test_asan_selfcheck>
        )
        add_executable(hps_test_ubsan_selfcheck tests/sanitizers/test_ubsan_signed_overflow.c)
        hps_enable_strict_warnings(hps_test_ubsan_selfcheck)
        hps_apply_build_profile(hps_test_ubsan_selfcheck)
        add_test(NAME hps_ubsan_selfcheck COMMAND
                ${Python3_EXECUTABLE}
                ${PROJECT_SOURCE_DIR}/tools/test_sanitizer_diagnostic.py
                --sanitizer ubsan
                --executable $<TARGET_FILE:hps_test_ubsan_selfcheck>
        )
    endif()

    # Optional standalone static-analysis targets (not part of normal build).
    # Keep intentionally invalid self-tests excluded.
    set(HPS_ANALYSIS_SOURCES
            ${PROJECT_SOURCE_DIR}/tests/portability/test_c89.c
            ${PROJECT_SOURCE_DIR}/tests/portability/test_language_standard.c
    )
    if(CMAKE_C_COMPILER_ID STREQUAL "Clang" AND HPS_C_STANDARD STREQUAL "90")
        find_program(HPS_CLANG_TIDY clang-tidy)
        if(HPS_CLANG_TIDY)
            add_custom_target(hps_analyze_clang_tidy
                    COMMAND ${HPS_CLANG_TIDY}
                    -p ${CMAKE_BINARY_DIR}
                    "-checks=-*,clang-analyzer-*,bugprone-*"
                    "-warnings-as-errors=*"
                    ${HPS_ANALYSIS_SOURCES}
                    WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}
                    COMMENT "HPS: Running clang-tidy analysis"
                    VERBATIM
            )
        endif()
    endif()
    find_program(HPS_CPPCHECK cppcheck)
    if(HPS_CPPCHECK AND HPS_C_STANDARD STREQUAL "90")
        add_custom_target(hps_analyze_cppcheck
                COMMAND ${HPS_CPPCHECK}
                --std=c89
                --enable=warning,style,performance,portability
                --force
                --error-exitcode=1
                ${HPS_ANALYSIS_SOURCES}
                WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}
                COMMENT "HPS: Running cppcheck analysis"
                VERBATIM
        )
    endif()
endif()
