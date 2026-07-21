add_library(threadPool threadPool.h threadPool.cpp)

target_include_directories(threadPool PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})