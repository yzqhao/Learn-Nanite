# debug_viewer executable
add_executable(debug_viewer
    main.cpp
)

target_link_libraries(debug_viewer PRIVATE core ${METIS_LIBRARY} ${GLFW_LIBRARY} ${ASSIMP_LIBRARY} ${FMT_LIBRARY})

# Set working directory for running
set_target_properties(debug_viewer PROPERTIES
    VS_DEBUGGER_WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
)
