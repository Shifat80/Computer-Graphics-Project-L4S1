cmake_minimum_required(VERSION 3.10)
project(SpaceShooter)

# Set C++ standard
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find OpenGL
find_package(OpenGL REQUIRED)

# Platform-specific settings
if(WIN32)
    # Windows with FreeGLUT
    set(FREEGLUT_DIR "C:/freeglut" CACHE PATH "FreeGLUT directory")
    
    include_directories(${FREEGLUT_DIR}/include)
    link_directories(${FREEGLUT_DIR}/lib)
    
    add_executable(SpaceShooter SpaceShooter.cpp)
    target_link_libraries(SpaceShooter ${OPENGL_LIBRARIES} freeglut glu32)
    
    # Copy FreeGLUT DLL to output directory
    if(EXISTS "${FREEGLUT_DIR}/bin/freeglut.dll")
        add_custom_command(TARGET SpaceShooter POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${FREEGLUT_DIR}/bin/freeglut.dll"
            $<TARGET_FILE_DIR:SpaceShooter>)
    endif()
    
elseif(APPLE)
    # macOS with built-in GLUT
    add_executable(SpaceShooter SpaceShooter.cpp)
    target_link_libraries(SpaceShooter ${OPENGL_LIBRARIES} "-framework GLUT")
    
else()
    # Linux with FreeGLUT
    find_package(GLUT REQUIRED)
    
    include_directories(${GLUT_INCLUDE_DIR})
    
    add_executable(SpaceShooter SpaceShooter.cpp)
    target_link_libraries(SpaceShooter ${OPENGL_LIBRARIES} ${GLUT_LIBRARIES})
endif()

# Print build information
message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")
message(STATUS "C++ compiler: ${CMAKE_CXX_COMPILER}")
message(STATUS "OpenGL libraries: ${OPENGL_LIBRARIES}")

if(WIN32)
    message(STATUS "FreeGLUT directory: ${FREEGLUT_DIR}")
endif()
