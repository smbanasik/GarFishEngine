set(SRC_DIRS
    "${CMAKE_CURRENT_SOURCE_DIR}/window_input"
    "${CMAKE_CURRENT_SOURCE_DIR}/aligar"
    "${CMAKE_CURRENT_SOURCE_DIR}/aligar_user"
    "${CMAKE_CURRENT_SOURCE_DIR}/vulkan_core"
    "${CMAKE_CURRENT_SOURCE_DIR}/renderer"
    "${CMAKE_CURRENT_SOURCE_DIR}/common"
    "${CMAKE_CURRENT_SOURCE_DIR}/vulkan_text"
)

set(SOURCES "")
set(HEADERS "")

foreach(dir IN LISTS SRC_DIRS)
    file(GLOB_RECURSE dir_sources CONFIGURE_DEPENDS "${dir}/*.cpp")
    file(GLOB_RECURSE dir_headers CONFIGURE_DEPENDS "${dir}/*.hpp")

    list(APPEND SOURCES ${dir_sources})
    list(APPEND HEADERS ${dir_headers})
endforeach()

source_group(
    TREE "${CMAKE_CURRENT_SOURCE_DIR}"
    FILES ${SOURCES} ${HEADERS}
)

add_executable(aligar
    ${SOURCES}
    ${HEADERS}
)

add_dependencies(aligar Shaders)

set_target_properties(aligar PROPERTIES
    LINKER_LANGUAGE CXX
    CXX_STANDARD 20
)

# TODO: temporary property to keep the shader and asset paths working until we get a program and config to resolve the paths via the code.
set_target_properties(aligar PROPERTIES VS_DEBUGGER_WORKING_DIRECTORY
   "$<TARGET_FILE_DIR:aligar>")

target_include_directories(aligar PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_include_directories(aligar PRIVATE
    ${CMAKE_BINARY_DIR}/generated
)


target_link_libraries(aligar PUBLIC aligar_deps)

add_custom_command(TARGET aligar POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_BINARY_DIR}/shaders
            $<TARGET_FILE_DIR:aligar>/shaders
)

# Assets
file(GLOB_RECURSE ASSETS CONFIGURE_DEPENDS
    "${PROJECT_SOURCE_DIR}/assets/*"
)

add_custom_command(TARGET aligar POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_SOURCE_DIR}/assets
    $<TARGET_FILE_DIR:aligar>/assets
)
