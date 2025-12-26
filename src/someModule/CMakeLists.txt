# Создаём статическую библиотеку
add_library(module STATIC
    utils.cpp
)

# Указываем, где находятся заголовки для этой библиотеки
target_include_directories(module PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})