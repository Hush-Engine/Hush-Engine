# Hush binding generator

# Determine if we're in MSVC or clang mode
if (CMAKE_CXX_COMPILER_ID STREQUAL "MSVC")
  message("We have detected msvc")
  set(HUSH_EXPORT_COMPATIBILITY_MODE msvc)
else()
  set(HUSH_EXPORT_COMPATIBILITY_MODE clang)
endif()


# Generate HushBindings.h and HushBindings.cpp with the host-side exporter.
set(HUSH_BINDING_ARGS -p ${CMAKE_BINARY_DIR}/compile_commands.json --compiler-target ${HUSH_EXPORT_COMPATIBILITY_MODE}
    ${CMAKE_CURRENT_SOURCE_DIR}/bindings.cpp)
if (EMSCRIPTEN)
    # Like reflection generation, parse with host Clang and explicit target
    # includes/defines rather than passing emcc-only flags such as --use-port.
    set(HUSH_BINDING_ARGS ${CMAKE_CURRENT_SOURCE_DIR}/bindings.cpp -- -std=c++20
        "$<LIST:TRANSFORM,$<TARGET_PROPERTY:HushBindings,INCLUDE_DIRECTORIES>,PREPEND,-I>"
        "$<LIST:TRANSFORM,$<TARGET_PROPERTY:HushBindings,COMPILE_DEFINITIONS>,PREPEND,-D>"
    )
endif()

add_custom_target(
        GenerateHushBindings
        COMMAND ${HUSH_EXPORT_BIN} ${HUSH_BINDING_ARGS}
        COMMAND_EXPAND_LISTS
        VERBATIM
        WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
        COMMENT "Generating Hush bindings..."
)

hush_add_library(TARGET_NAME HushBindings
        LIB_TYPE OBJECT
        SRCS bindings.cpp
)

# HushBindings depends on the GenerateHushBindings target to ensure that the bindings are generated before compiling the library

add_dependencies(HushBindings GenerateHushBindings)

add_library(Hush::Bindings ALIAS HushBindings)

target_link_libraries(HushBindings PUBLIC
        Hush::Threading
        Hush::Engine
        Hush::Input
        Hush::Core
        Hush::Modules
        Hush::Memory
)
