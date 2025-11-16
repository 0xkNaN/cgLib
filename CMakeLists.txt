cmake_minimum_required(VERSION 3.30)
project(cgLib)

set(CMAKE_CXX_STANDARD            20)
set(CMAKE_CXX_STANDARD_REQUIRED   ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)


add_subdirectory(vendored/SDL EXCLUDE_FROM_ALL)
# add_subdirectory(vendored/SDL_image EXCLUDE_FROM_ALL)
# add_subdirectory(vendored/SDL_ttf EXCLUDE_FROM_ALL)
# add_subdirectory(vendored/SDL_mixer EXCLUDE_FROM_ALL)
# add_subdirectory(vendored/SDL_net EXCLUDE_FROM_ALL)
# add_subdirectory(vendored/SDL_rtf EXCLUDE_FROM_ALL)


add_executable(${PROJECT_NAME} src/main.cpp)

target_link_libraries(${PROJECT_NAME} PRIVATE 
    SDL3::SDL3 
    # SDL3_image::SDL3_image 
    # SDL3_ttf::SDL3_ttf 
    # SDL3_mixer::SDL3_mixer 
    # SDL3_net::SDL3_net 
    # SDL3_rtf::SDL3_rtf
)


