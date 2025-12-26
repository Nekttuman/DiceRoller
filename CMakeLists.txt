cmake_minimum_required(VERSION 3.20)
project(MyModularProject CXX)

# Включаем подпроекты (модули)
add_subdirectory(src/someModule)

# Собираем основное приложение
set(SOURCES
    src/main.cpp
)

add_executable(my_app ${SOURCES})

# Подключаем заголовочные файлы
target_include_directories(my_app PRIVATE src/someModule)

# Линкуем модули
target_link_libraries(my_app PRIVATE module)