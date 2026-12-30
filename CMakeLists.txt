cmake_minimum_required(VERSION 3.16)
project(MittProjekt CXX C)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Hitta SDL2 på Ubuntu
find_package(SDL2 REQUIRED)

# Hitta alla dina .cpp-filer i src/ (inklusive undermappar)
file(GLOB_RECURSE APP_SOURCES "src/*.cpp")

# Skapa körbar fil tillsammans med GLAD
add_executable(${PROJECT_NAME}
    ${APP_SOURCES}
    libs/glad/src/glad.c
)

# Inkluderingsmappar
target_include_directories(${PROJECT_NAME} PRIVATE
    include
    libs
    libs/glad/include
    ${SDL2_INCLUDE_DIRS}
)

# Länka SDL2 och OpenGL (Linux)
target_link_libraries(${PROJECT_NAME} PRIVATE
    ${SDL2_LIBRARIES}
    GL
    dl
)

