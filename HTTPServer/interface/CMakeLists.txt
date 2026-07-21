add_library(interface STATIC mainwindow.h mainwindow.cpp mainwindow.ui)

target_include_directories(interface PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_BINARY_DIR}
)

target_link_libraries(interface PUBLIC Qt6::Widgets server)