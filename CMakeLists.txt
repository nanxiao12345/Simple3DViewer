cmake_minimum_required(VERSION 3.20)

project(Simple3DViewer VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Some third-party projects still declare very old CMake minimum versions.
# Newer CMake may error on that; this tells CMake the effective policy baseline.
set(CMAKE_POLICY_VERSION_MINIMUM 3.5)

# Qt: enable automoc (Q_OBJECT) for headers in target sources.
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 6.5 REQUIRED COMPONENTS Widgets OpenGL OpenGLWidgets)
find_package(OpenGL REQUIRED)

# Third-party dependencies
# Prefer system/vcpkg packages when available; otherwise fetch sources.
option(SIMPLE3DVIEWER_FETCH_DEPS "Fetch glm/assimp if not found" ON)

find_package(glm CONFIG QUIET)
find_package(assimp CONFIG QUIET)

if (SIMPLE3DVIEWER_FETCH_DEPS AND (NOT glm_FOUND OR NOT assimp_FOUND))
    include(FetchContent)

    if (NOT glm_FOUND)
        # glm is header-only.
        FetchContent_Declare(
            glm
            GIT_REPOSITORY https://github.com/g-truc/glm.git
            GIT_TAG 0.9.9.8
        )
        FetchContent_MakeAvailable(glm)
    endif()

    if (NOT assimp_FOUND)
        set(ASSIMP_BUILD_TESTS OFF CACHE BOOL "" FORCE)
        set(ASSIMP_INSTALL OFF CACHE BOOL "" FORCE)
        set(ASSIMP_NO_EXPORT ON CACHE BOOL "" FORCE)
        set(ASSIMP_BUILD_ASSIMP_TOOLS OFF CACHE BOOL "" FORCE)
        set(ASSIMP_BUILD_ZLIB ON CACHE BOOL "" FORCE)
        set(ASSIMP_WARNINGS_AS_ERRORS OFF CACHE BOOL "" FORCE)

        FetchContent_Declare(
            assimp
            GIT_REPOSITORY https://github.com/assimp/assimp.git
            GIT_TAG v5.3.1
        )
        FetchContent_MakeAvailable(assimp)
    endif()
endif()

if (NOT glm_FOUND AND NOT TARGET glm::glm)
    message(FATAL_ERROR "glm not found. Install it (e.g. via vcpkg) or set SIMPLE3DVIEWER_FETCH_DEPS=ON.")
endif()
if (NOT assimp_FOUND AND NOT TARGET assimp::assimp)
    message(FATAL_ERROR "assimp not found. Install it (e.g. via vcpkg) or set SIMPLE3DVIEWER_FETCH_DEPS=ON.")
endif()

add_executable(Simple3DViewer
    src/main.cpp

    src/ui/MainWindow.h
    src/ui/MainWindow.cpp
    src/ui/ControlPanel.h
    src/ui/ControlPanel.cpp

    src/render/ModelViewerWidget.h
    src/render/ModelViewerWidget.cpp
    src/render/Camera.h
    src/render/Camera.cpp
    src/render/Grid.h
    src/render/Grid.cpp
    src/render/Shader.h
    src/render/Shader.cpp

    src/model/Vertex.h
    src/model/Mesh.h
    src/model/Mesh.cpp
    src/model/Model.h
    src/model/Model.cpp

    src/third_party/glad/glad.cpp
)

target_include_directories(Simple3DViewer
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
        ${CMAKE_CURRENT_SOURCE_DIR}/src/third_party/glad/include
)

if (MSVC)
    target_compile_options(Simple3DViewer PRIVATE /W4 /permissive-)
else()
    target_compile_options(Simple3DViewer PRIVATE -Wall -Wextra -Wpedantic)
endif()

target_link_libraries(Simple3DViewer PRIVATE
    Qt6::Widgets
    Qt6::OpenGL
    Qt6::OpenGLWidgets
    OpenGL::GL
    glm::glm
    assimp::assimp
)

set_target_properties(Simple3DViewer PROPERTIES WIN32_EXECUTABLE TRUE)
