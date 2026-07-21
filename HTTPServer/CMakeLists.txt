# CMakeList.txt : CMake project for HTTPServer, include source and define
# project specific logic here.
#
list(APPEND CMAKE_PREFIX_PATH "/opt/Qt/6.11.1/gcc_64")

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Widgets)

add_subdirectory("libs/fileManager")
add_subdirectory("libs/threadPool")
add_subdirectory("libs/server")
add_subdirectory("interface")

# Add source to this project's executable.
add_executable (HTTPServer "HTTPServer.cpp" "HTTPServer.h")

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET HTTPServer PROPERTY CXX_STANDARD 20)
endif() 

target_link_libraries(HTTPServer PRIVATE Qt6::Widgets interface)

set(PAGES_SRC_DIR "${CMAKE_SOURCE_DIR}/pages")
set(PAGES_DST_DIR "${CMAKE_CURRENT_BINARY_DIR}")

add_custom_command(
    TARGET HTTPServer POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${PAGES_SRC_DIR}"
        "${PAGES_DST_DIR}"
    COMMENT "Copying html, css, javascript and etc to build directory..."
)
# TODO: Add tests and install targets if needed.
