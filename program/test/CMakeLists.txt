# test executable
add_executable(test_exe
    main.cpp
    engine.cpp
    test/test.cpp
    test/test1.cpp
    test/test2.cpp
    test/mesh_simplify1.cpp
)

set_target_properties(test_exe PROPERTIES OUTPUT_NAME test)

target_link_libraries(test_exe PRIVATE core ${ASSIMP_LIBRARY} ${FMT_LIBRARY})

# metis dependency for test1
if(METIS_INCLUDE_DIR AND METIS_LIBRARY)
    target_include_directories(test_exe PRIVATE ${METIS_INCLUDE_DIR})
    target_link_libraries(test_exe PRIVATE ${METIS_LIBRARY})
    target_link_libraries(test_exe PRIVATE ${GLFW_LIBRARY})
endif()

# Set working directory for running
set_target_properties(test_exe PROPERTIES
    VS_DEBUGGER_WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
)
