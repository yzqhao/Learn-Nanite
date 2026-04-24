# viewer executable
add_executable(viewer
    main.cpp
)

target_link_libraries(viewer PRIVATE core ${GLFW_LIBRARY} ${ASSIMP_LIBRARY} ${FMT_LIBRARY})

# Set working directory for running
set_target_properties(viewer PROPERTIES
    VS_DEBUGGER_WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
)
