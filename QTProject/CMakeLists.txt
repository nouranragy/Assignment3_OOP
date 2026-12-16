cmake_minimum_required(VERSION 3.16)

project(untitled VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)

set(PROJECT_SOURCES
        main.cpp
        mainwindow.cpp
        mainwindow.h
        mainwindow.ui
)

if(${QT_VERSION_MAJOR} GREATER_EQUAL 6)
    qt_add_executable(untitled
        MANUAL_FINALIZATION
        ${PROJECT_SOURCES}





        WordGameWindow.h
        BoardGame_Framework.h
        Word_Game.h
        Word_Game.cpp
        WordGameWindow.cpp
        # build/Desktop_Qt_6_12_0_MinGW_64_bit_Debug/dic.txt
        TicTacToe5x5_Game.h
        TicTacToe5x5_Game.cpp
        TicTacToe5x5Window.h
        TicTacToe5x5Window.cpp
        Obstacles_Game.h
        # Word_Game.cpp
        ObstaclesWindow.h
        ObstaclesWindow.cpp
        Obstacles_Game.cpp
        SUS.cpp
        SUS.h
        SUSWindow.h
        SUSWindow.cpp
        fourInaRow.cpp
        fourInaRow.h
        fourInARowWindow.h
        fourInARowWindow.cpp
        Misere_Game.h
        Misere_Game.cpp
        MisereWindow.h
        MisereWindow.cpp
        Diamond_Game.h
        Diamond_Game.cpp
        DiamondWindow.h
        DiamondWindow.cpp
        Memory_XO.h
        Memory_XO.cpp
        MemoryWindow.h
        MemoryWindow.cpp
        Infinity_Game.h
        Infinity_Game.cpp
        InfinityWindow.h
        InfinityWindow.cpp
        Pyramid_XO.h
        Pyramid_XO.cpp
        PyramidWindow.h
        PyramidWindow.cpp
        XO4x4.h
        XO4x4.cpp
        XO4x4Window.h
        XO4x4Window.cpp
             resources.qrc
    )
# Define target properties for Android with Qt 6 as:
#    set_property(TARGET untitled APPEND PROPERTY QT_ANDROID_PACKAGE_SOURCE_DIR
#                 ${CMAKE_CURRENT_SOURCE_DIR}/android)
# For more information, see https://doc.qt.io/qt-6/qt-add-executable.html#target-creation
else()
    if(ANDROID)
        add_library(untitled SHARED
            ${PROJECT_SOURCES}
        )
# Define properties for Android with Qt 5 after find_package() calls as:
#    set(ANDROID_PACKAGE_SOURCE_DIR "${CMAKE_CURRENT_SOURCE_DIR}/android")
    else()
        add_executable(untitled
            ${PROJECT_SOURCES}
        )
    endif()
endif()

target_link_libraries(untitled PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)

# Qt for iOS sets MACOSX_BUNDLE_GUI_IDENTIFIER automatically since Qt 6.1.
# If you are developing for iOS or macOS you should consider setting an
# explicit, fixed bundle identifier manually though.
if(${QT_VERSION} VERSION_LESS 6.1.0)
  set(BUNDLE_ID_OPTION MACOSX_BUNDLE_GUI_IDENTIFIER com.example.untitled)
endif()
set_target_properties(untitled PROPERTIES
    ${BUNDLE_ID_OPTION}
    MACOSX_BUNDLE_BUNDLE_VERSION ${PROJECT_VERSION}
    MACOSX_BUNDLE_SHORT_VERSION_STRING ${PROJECT_VERSION_MAJOR}.${PROJECT_VERSION_MINOR}
    MACOSX_BUNDLE TRUE
    WIN32_EXECUTABLE TRUE
)

include(GNUInstallDirs)
install(TARGETS untitled
    BUNDLE DESTINATION .
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)

if(QT_VERSION_MAJOR EQUAL 6)
    qt_finalize_executable(untitled)
endif()
