cmake_minimum_required(VERSION 3.21)
project(KantaProDJ VERSION 0.2.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt6 6.6 REQUIRED COMPONENTS
    Core Gui Qml Quick QuickControls2 Multimedia Network WebEngineQuick
)
qt_standard_project_setup(REQUIRES 6.6)

qt_add_executable(KantaProDJ
    src/main.cpp
    src/core/SessionState.h src/core/SessionState.cpp
    src/audio/AudioEngine.h src/audio/AudioEngine.cpp
    src/video/VideoOutputManager.h src/video/VideoOutputManager.cpp
    src/youtube/YouTubeSearchModel.h src/youtube/YouTubeSearchModel.cpp
    src/decks/DeckSourceController.h src/decks/DeckSourceController.cpp
)

qt_add_qml_module(KantaProDJ
    URI KantaProDJ
    VERSION 1.0
    QML_FILES qml/Main.qml
)

target_link_libraries(KantaProDJ PRIVATE
    Qt6::Core Qt6::Gui Qt6::Qml Qt6::Quick Qt6::QuickControls2
    Qt6::Multimedia Qt6::Network Qt6::WebEngineQuick
)

set_target_properties(KantaProDJ PROPERTIES
    MACOSX_BUNDLE TRUE
    MACOSX_BUNDLE_GUI_IDENTIFIER "com.kantapro.dj"
    MACOSX_BUNDLE_BUNDLE_VERSION "0.2.0"
    MACOSX_BUNDLE_SHORT_VERSION_STRING "0.2.0"
    MACOSX_BUNDLE_BUNDLE_NAME "KantaProDJ"
)
