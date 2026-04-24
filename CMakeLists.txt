cmake_minimum_required(VERSION 3.20)
project(Learn-Nanite LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# MSVC: Use UTF-8 source and execution character set
if(MSVC)
    add_compile_options(/utf-8)
endif()

# ============================================
# Vulkan SDK (from environment variable)
# ============================================
if(DEFINED ENV{VULKAN_SDK})
    set(VULKAN_SDK $ENV{VULKAN_SDK})
    message(STATUS "Vulkan SDK: ${VULKAN_SDK}")
else()
    message(FATAL_ERROR "VULKAN_SDK environment variable not set")
endif()

set(Vulkan_INCLUDE_DIRS ${VULKAN_SDK}/Include)
set(Vulkan_LIBRARIES ${VULKAN_SDK}/Lib/vulkan-1.lib)

# Project include and lib directories
set(PROJECT_INCLUDE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/include)
set(PROJECT_LIB_DIR ${CMAKE_CURRENT_SOURCE_DIR}/lib)

set(METIS_LIBRARY ${PROJECT_LIB_DIR}/metis.lib)
set(FMT_LIBRARY ${PROJECT_LIB_DIR}/fmtd.lib)
set(GLFW_LIBRARY ${PROJECT_LIB_DIR}/glfw3.lib)
set(ASSIMP_LIBRARY ${PROJECT_LIB_DIR}/assimp.lib)

# ============================================
# Core static library (all sources except program)
# ============================================
set(CORE_SOURCES
    # mesh
    mesh/mesh.cpp
    # mesh_simplify
    mesh_simplify/bit_array.cpp
    mesh_simplify/hash_table.cpp
    mesh_simplify/heap.cpp
    mesh_simplify/mesh_simplify.cpp
    # virtual_mesh
    virtual_mesh/bounds.cpp
    virtual_mesh/cluster.cpp
    virtual_mesh/partitioner.cpp
    virtual_mesh/virtual_mesh.cpp
    # vk
    vk/buffer/buffer.cpp
    vk/command_buffer/command_buffer.cpp
    vk/command_buffer/command_buffer_allocator.cpp
    vk/command_buffer/commands/barrier.cpp
    vk/command_buffer/commands/bind_push.cpp
    vk/command_buffer/commands/drawcall.cpp
    vk/command_buffer/commands/render_pass.cpp
    vk/command_buffer/commands/set_state.cpp
    vk/commit.cpp
    vk/image/image.cpp
    vk/image/swapchain.cpp
    vk/memory_allocator.cpp
    vk/pipeline/compute.cpp
    vk/pipeline/graphics.cpp
    vk/sampler.cpp
    vk/shader.cpp
    vk/vk_context.cpp
    vk/write_bindless_set.cpp
    # vk_win
    vk_win/window.cpp
)

set(CORE_HEADERS
    # mesh
    mesh/mesh.h
    mesh/mesh_util.h
    # mesh_simplify
    mesh_simplify/bit_array.h
    mesh_simplify/hash_table.h
    mesh_simplify/heap.h
    mesh_simplify/mesh_simplify.h
    # rlib
    rlib/option.h
    rlib/range.h
    rlib/result.h
    rlib/rusty-iter.h
    # util
    util/timer.h
    util/types.h
    util/vec_math.h
    util/vec_types.h
    # virtual_mesh
    virtual_mesh/bounds.h
    virtual_mesh/cluster.h
    virtual_mesh/partitioner.h
    virtual_mesh/virtual_mesh.h
    # vk
    vk/bindless_layout.h
    vk/descriptor_set.h
    vk/error.h
    vk/format.h
    vk/sampler.h
    vk/shader.h
    vk/vk.h
    vk/vk_check.h
    vk/vk_context.h
    vk/image/aspect.h
    vk/image/dimensions.h
    vk/image/image.h
    vk/image/image_view.h
    vk/image/layout.h
    vk/image/swapchain.h
    vk/pipeline/compute.h
    vk/pipeline/depth_stencil.h
    vk/pipeline/dynamic_state.h
    vk/pipeline/graphics.h
    vk/pipeline/input_assembly.h
    vk/pipeline/pipeline.h
    vk/pipeline/rasterization.h
    vk/pipeline/render_pass.h
    vk/pipeline/vertex_input.h
    vk/pipeline/viewport.h
    vk/command_buffer/command_buffer.h
    vk/command_buffer/command_buffer_allocator.h
    vk/command_buffer/commands/barrier.h
    vk/command_buffer/commands/bind_push.h
    vk/command_buffer/commands/drawcall.h
    vk/command_buffer/commands/render_pass.h
    vk/command_buffer/commands/set_state.h
    vk/buffer/buffer.h
    vk/commit.h
    vk/memory_allocator.h
    vk/write_bindless_set.h
    # vk_win
    vk_win/window.h
)

add_library(core STATIC ${CORE_SOURCES} ${CORE_HEADERS})

target_include_directories(core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${PROJECT_INCLUDE_DIR}
    ${Vulkan_INCLUDE_DIRS}
)

target_link_libraries(core PUBLIC
    ${Vulkan_LIBRARIES}
)

if(CO_INCLUDE_DIR)
    target_include_directories(core PUBLIC ${CO_INCLUDE_DIR})
endif()

# ============================================
# Executable targets
# ============================================
add_subdirectory(program/debug_viewer)
add_subdirectory(program/lod_viewer)
add_subdirectory(program/viewer)
add_subdirectory(program/test)
