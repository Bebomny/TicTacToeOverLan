cmake_minimum_required(VERSION 4.0)
project(TicTacToeOverLan LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 26)

set(CMAKE_EXE_LINKER_FLAGS "-static")

include(FetchContent)
FetchContent_Declare(SFML
        GIT_REPOSITORY https://github.com/SFML/SFML.git
        GIT_TAG 3.0.2
        GIT_SHALLOW ON
        EXCLUDE_FROM_ALL
        SYSTEM)
FetchContent_MakeAvailable(SFML)

add_executable(TicTacToeOverLan src/main.cpp
        src/common/GameDefinitions.h
        src/common/NetworkProtocol.h
        src/client/GameClient.cpp
        src/client/GameClient.h
        src/client/NetworkManager.cpp
        src/client/NetworkManager.h
        src/common/Utils.h
        src/server/InternalGameServer.cpp
        src/server/InternalGameServer.h
        src/server/ClientContext.h
        src/server/ServerUtils.cpp
        src/server/ServerUtils.h
        src/client/ui/widgets/ButtonWidget.cpp
        src/client/ui/widgets/ButtonWidget.h
        src/client/ui/BoardRenderer.cpp
        src/client/ui/BoardRenderer.h
        src/server/WinValidator.cpp
        src/server/WinValidator.h
        src/common/RollingAverage.h
        src/common/LongLongRollingAverage.cpp
        src/common/LongLongRollingAverage.h
        src/common/resources/JetBrainsMonoRegularFont.h
        src/client/ui/widgets/TextFieldWidget.cpp
        src/client/ui/widgets/TextFieldWidget.h
        src/client/ui/widgets/Widget.h
        src/client/ui/DrawUtils.h
        src/common/resources/WindowIcon.h
        src/client/ClientGameState.h
        src/client/ClientNetworkHandler.cpp
        src/client/ClientNetworkHandler.h
        src/client/ui/Screen.h
        src/client/ui/Screen.h
        src/client/ui/screens/MainMenuScreen.cpp
        src/client/ui/screens/MainMenuScreen.h
        src/client/ui/screens/GameRoomScreen.cpp
        src/client/ui/screens/GameRoomScreen.h
        src/client/ui/screens/ActiveGameScreen.cpp
        src/client/ui/screens/ActiveGameScreen.h
        src/client/ui/DebugOverlay.cpp
        src/client/ui/DebugOverlay.h
        src/common/DebugUtils.h
        src/client/ReplayManager.cpp
        src/client/ReplayManager.h
        src/client/ui/screens/ReplayGameScreen.cpp
        src/client/ui/screens/ReplayGameScreen.h)

target_link_libraries(TicTacToeOverLan PRIVATE Ws2_32)
target_link_libraries(TicTacToeOverLan PRIVATE SFML::Graphics)
