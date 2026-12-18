cmake_minimum_required(VERSION 3.16)
project(DX12Homework LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(DX12Homework WIN32
    src/main.cpp
    src/Window.h
    src/Window.cpp
    src/InputDevice.h
    src/InputDevice.cpp
    src/Timer.h
    src/Timer.cpp
    src/Framework.h
    src/Framework.cpp
)

target_link_libraries(DX12Homework PRIVATE
    d3d12
    dxgi
    d3dcompiler
)

add_custom_command(TARGET DX12Homework POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CMAKE_SOURCE_DIR}/shaders/shaders.hlsl"
        "$<TARGET_FILE_DIR:DX12Homework>/shaders.hlsl"
)
