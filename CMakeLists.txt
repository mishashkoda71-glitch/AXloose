cmake_minimum_required(VERSION 3.21)
project(AXlooseOverlay VERSION 0.1.0 LANGUAGES CXX)

if(NOT WIN32)
    message(FATAL_ERROR "AXloose Overlay currently supports Windows only.")
endif()

add_executable(AXloose WIN32
    src/main.cpp
)

target_compile_features(AXloose PRIVATE cxx_std_20)
target_compile_definitions(AXloose PRIVATE UNICODE _UNICODE WIN32_LEAN_AND_MEAN NOMINMAX)
target_link_libraries(AXloose PRIVATE user32 gdi32)

if(MSVC)
    target_compile_options(AXloose PRIVATE /W4 /permissive- /EHsc)
endif()
