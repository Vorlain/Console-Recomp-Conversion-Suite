cmake_minimum_required(VERSION 3.20)
project(ConsoleRecompConversionSuite LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(recomp_pc_backends STATIC
    backends/gl_backend.cpp
    backends/dx11_backend.cpp
    backends/dx12_backend.cpp
)
target_include_directories(recomp_pc_backends PUBLIC backends)

if(WIN32)
    target_link_libraries(recomp_pc_backends PUBLIC opengl32 d3d11 d3d12 dxgi d3dcompiler)
endif()
