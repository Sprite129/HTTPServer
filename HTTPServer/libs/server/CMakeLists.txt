add_library(server server.h server.cpp)

target_include_directories(server PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(server PUBLIC fileManager threadPool Qt6::Widgets)