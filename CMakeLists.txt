cmake_minimum_required(VERSION 3.21)
project(PetGameProject)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)

list(PREPEND CMAKE_PREFIX_PATH "$ENV{HOME}/Qt/6.12.0/macos")

find_package(Qt6 REQUIRED COMPONENTS Widgets Svg)

add_executable(PetGameProject MACOSX_BUNDLE
        main.cpp
        MainWindow.h
        MainWindow.cpp
        mainwindow.ui
        core/Pet.h
        core/GameConfig.h
        core/ControlStrategy.h
        model/GameModel.h
        model/GameModel.cpp
        viewer/PetRenderer.h
        viewer/PetRenderer.cpp
        viewer/GameWidget.h
        viewer/GameWidget.cpp
        controller/GameController.h
        controller/GameController.cpp)
set_target_properties(PetGameProject PROPERTIES
        MACOSX_BUNDLE_BUNDLE_NAME "Коты и попугаи"
        MACOSX_BUNDLE_GUI_IDENTIFIER "ru.petgame.catsandparrots"
        MACOSX_BUNDLE_BUNDLE_VERSION "1.0"
        MACOSX_BUNDLE_SHORT_VERSION_STRING "1.0")
target_link_libraries(PetGameProject PRIVATE Qt6::Widgets Qt6::Svg)
target_include_directories(PetGameProject PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_compile_definitions(PetGameProject PRIVATE PETGAME_ASSET_SOURCE_DIR="${CMAKE_CURRENT_SOURCE_DIR}/assets")

add_custom_command(TARGET PetGameProject POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_CURRENT_SOURCE_DIR}/assets $<TARGET_FILE_DIR:PetGameProject>/../Resources/assets)

