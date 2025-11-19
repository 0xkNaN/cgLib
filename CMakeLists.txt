cmake_minimum_required(VERSION 3.30)
project(cgLib)

set(CMAKE_CXX_STANDARD            20)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD_REQUIRED True)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# set the output directory for built objects.
# This makes sure that the dynamic library goes into the build directory automatically.
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/$<CONFIGURATION>")


add_subdirectory(vendored/SDL EXCLUDE_FROM_ALL)
# add_subdirectory(vendored/SDL_image EXCLUDE_FROM_ALL)
# add_subdirectory(vendored/SDL_ttf EXCLUDE_FROM_ALL)
# add_subdirectory(vendored/SDL_mixer EXCLUDE_FROM_ALL)
# add_subdirectory(vendored/SDL_net EXCLUDE_FROM_ALL)
# add_subdirectory(vendored/SDL_rtf EXCLUDE_FROM_ALL)

add_subdirectory(vendored/flecs EXCLUDE_FROM_ALL)


add_executable(${PROJECT_NAME} 
  src/main.cpp
  vendored/imgui/imgui.cpp
  vendored/imgui/imgui_draw.cpp
  vendored/imgui/imgui_impl_sdl3.cpp
  vendored/imgui/imgui_impl_sdlrenderer3.cpp
  vendored/imgui/imgui_tables.cpp
  vendored/imgui/imgui_widgets.cpp
)

target_link_libraries(${PROJECT_NAME} PRIVATE 
    SDL3::SDL3 
    # SDL3_image::SDL3_image 
    # SDL3_ttf::SDL3_ttf 
    # SDL3_mixer::SDL3_mixer 
    # SDL3_net::SDL3_net 
    # SDL3_rtf::SDL3_rtf
    flecs::flecs
)


target_include_directories(${PROJECT_NAME} PRIVATE 
    src
    vendored/imgui
)


