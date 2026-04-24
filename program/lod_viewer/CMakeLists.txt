# lod_viewer executable
add_executable(lod_viewer
    main.cpp
)

target_link_libraries(lod_viewer PRIVATE core ${METIS_LIBRARY} ${GLFW_LIBRARY} ${ASSIMP_LIBRARY} ${FMT_LIBRARY})

# Set working directory for running
set_target_properties(lod_viewer PROPERTIES
    VS_DEBUGGER_WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
)
