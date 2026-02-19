cmake_minimum_required(VERSION 3.16)
project(Game)

set(CMAKE_CXX_STANDARD 20)

# Опция для включения GUI
option(WITH_GUI "Build with GUI interface" ON)
option(SNAKE "Build snake game" OFF)
option(TEST "Build game with test" OFF)  # Исправлена опечатка: запятая на пробел

# Условное включение AUTOMOC только для GUI
if(WITH_GUI)
    set(CMAKE_AUTOMOC ON)
endif()

# Условный поиск библиотек
if(WITH_GUI)
    # Для GUI версии ищем Qt
    find_package(Qt6 REQUIRED COMPONENTS Widgets)
else()
    # Для терминальной версии ищем ncurses
    find_package(Curses QUIET)
endif()

# Добавление тестовых библиотек при включенном TEST
if(TEST)
    if(SNAKE)
        # Добавляем Google Test для Snake
        include(FetchContent)
        FetchContent_Declare(
            googletest
            GIT_REPOSITORY https://github.com/google/googletest.git
            GIT_TAG v1.14.0
        )
        FetchContent_MakeAvailable(googletest)
        
        # Включаем CTest
        enable_testing()
        
        message(STATUS "Google Test added for Snake tests")
    else()
        # Добавляем библиотеку Check для Tetris
        message(STATUS "Check library added for Tetris tests")
    endif()
endif()

if(SNAKE AND NOT TEST)
    set_source_files_properties(game/main.c PROPERTIES LANGUAGE CXX)
endif()

if(NOT TEST)
    # Базовые файлы
    set(APP_SOURCES
        game/main.c
    )
endif()

if(SNAKE AND TEST)
    set(APP_SOURCES
        snakeTest/main.cpp
    )
    set_source_files_properties(snakeTest/main.cpp PROPERTIES LANGUAGE CXX)
endif()

if(NOT SNAKE AND TEST)  
    set(APP_SOURCES
        tetrisTest/main.c
    )
endif()

if(SNAKE)
    list(APPEND APP_SOURCES
            snake/model/model.cpp
            snake/model/timer/timer.cpp
            snake/model/snake/snake.cpp
            snake/model/field/field.cpp
            snake/model/PositionGenerator/PositionGenerator.cpp
            snake/model/GameRules/GameRules.cpp
            snake/controller/controller.cpp
            snake/model/HighScore/HighScoreWriter.cpp
    )
else()
    list(APPEND APP_SOURCES
            tetris/model/model.c  
            tetris/model/back_for_model/back_for_model.c 
            tetris/controller/controller.c
    )
    # m библиотека будет добавлена позже условно
endif()

# Добавляем GUI файлы если опция включена
if(WITH_GUI AND NOT TEST)
    list(APPEND APP_SOURCES
        ../GUI/desctop/UIInstance/Instance.cpp
        ../GUI/desctop/UIEngine/Engine.cpp
        ../GUI/desctop/view.cpp
    )
endif()
if(NOT WITH_GUI AND NOT TEST)
    list(APPEND APP_SOURCES
        ../GUI/terminal/view.c
    )
endif()

add_executable(Game ${APP_SOURCES})

target_compile_options(Game PRIVATE
    -Wall
    -Wextra
    -Werror
)

# Подключение тестовых библиотек к исполняемому файлу
if(TEST)
    if(SNAKE)
        # Линковка с GTest для Snake
        target_link_libraries(Game 
            GTest::gtest
            GTest::gtest_main
            GTest::gmock
        )
        target_include_directories(Game PRIVATE ${gtest_SOURCE_DIR}/include)
        
        # Добавляем тесты, если есть отдельные тестовые файлы
        if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/snake/tests")
            add_subdirectory(snake/tests)
        endif()
    else()
        find_package(PkgConfig REQUIRED)
        pkg_check_modules(CHECK REQUIRED check)
        
        target_link_libraries(Game ${CHECK_LINK_LIBRARIES})
        target_include_directories(Game PRIVATE ${CHECK_INCLUDE_DIRS})
        target_compile_options(Game PRIVATE ${CHECK_CFLAGS_OTHER})
        target_compile_definitions(Game PRIVATE WITH_CHECK)
        
        message(STATUS "Check found via pkg-config: ${CHECK_LINK_LIBRARIES}")

    endif()
endif()

# Условное подключение библиотек и настройка компиляции
if(WITH_GUI AND NOT TEST)
    target_link_libraries(Game Qt6::Widgets)
    target_compile_definitions(Game PRIVATE WITH_GUI)
    
    # Для GUI версии добавляем директории с заголовками
    target_include_directories(Game PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/GUI/desctop
    )
endif()

if(NOT WITH_GUI AND NOT TEST)
    # Для терминальной версии линкуем ncurses
    if(CURSES_FOUND)
        target_link_libraries(Game ${CURSES_LIBRARIES})
        if(CURSES_INCLUDE_DIRS)
            target_include_directories(Game PRIVATE ${CURSES_INCLUDE_DIRS})
        endif()
    else()
        target_link_libraries(Game ncurses)
    endif()
    
    target_compile_definitions(Game PRIVATE NO_GUI)
    
    # Для ncurses могут потребоваться специальные определения
    target_compile_definitions(Game PRIVATE 
        _XOPEN_SOURCE_EXTENDED
        _POSIX_C_SOURCE=200809L
    )
    
    # Добавляем директорию с терминальными заголовками
    target_include_directories(Game PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/GUI/terminal
    )
    
    # Для C файлов может потребоваться установить стандарт
    set_source_files_properties(GUI/terminal/view.c PROPERTIES
        C_STANDARD 11
        C_STANDARD_REQUIRED ON
    )
endif()

if(NOT SNAKE)
    if(UNIX)
        target_link_libraries(Game m)
    endif()
endif()

# Общие директории с заголовками для всех версий
target_include_directories(Game PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/model
    ${CMAKE_CURRENT_SOURCE_DIR}/controller
    ${CMAKE_CURRENT_SOURCE_DIR}/game
)

# Общие определения для всех версий
target_compile_definitions(Game PRIVATE
    PROJECT_NAME="Game"
    VERSION="1.0.0"
)

# Настройки для разных конфигураций сборки
if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    target_compile_definitions(Game PRIVATE DEBUG=1)
    if(WITH_GUI)
        target_compile_definitions(Game PRIVATE QT_DEBUG)
    endif()
else()
    target_compile_definitions(Game PRIVATE NDEBUG=1)
endif()

# Вывод информации о конфигурации
message(STATUS "Configuration:")
message(STATUS "  SNAKE: ${SNAKE}")
message(STATUS "  TEST: ${TEST}")
message(STATUS "  WITH_GUI: ${WITH_GUI}")
if(TEST)
    if(SNAKE)
        message(STATUS "  Test library: Google Test")
    else()
        message(STATUS "  Test library: Check")
    endif()
endif()