cmake_minimum_required(VERSION 3.20)
project(FlightCockpitRadarSimulator 
    VERSION 1.0.0 
    DESCRIPTION "3D Flight Cockpit & Radar Navigation Display"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(CMAKE_COMPILER_IS_GNUCXX)
    add_compile_options(-Wall -Wextra -O2)
endif()

# Locate OpenGL, GLU, and FreeGLUT
find_package(OpenGL REQUIRED)
find_package(GLUT REQUIRED)

include_directories(
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${OPENGL_INCLUDE_DIRS}
    ${GLUT_INCLUDE_DIRS}
)

# Collect all project C++ sources
file(GLOB_RECURSE PROJECT_SOURCES "src/*.cpp")

add_executable(FlightSimulator ${PROJECT_SOURCES})

# Target Link Libraries
target_link_libraries(FlightSimulator PRIVATE
    ${OPENGL_LIBRARIES}
    GLUT::GLUT
    glu32
    opengl32
)

if(WIN32)
    # Ensure libfreeglut.dll is copied to the executable directory
    add_custom_command(TARGET FlightSimulator POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "C:/msys64/ucrt64/bin/libfreeglut.dll"
            $<TARGET_FILE_DIR:FlightSimulator>
        COMMENT "Copying libfreeglut.dll to output folder"
    )
endif()
