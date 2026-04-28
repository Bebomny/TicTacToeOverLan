# TicTacToeOverLan Structure Overview

## Preface

This overview was written in markdown and then converted into a pdf using a python script. 
I wasn't able to fix all the formatting issues that brought. The original file can be seen here: [https://github.com/Bebomny/TicTacToeOverLan/blob/main/STRUCTURE_OVERVIEW.md](https://github.com/Bebomny/TicTacToeOverLan/blob/main/STRUCTURE_OVERVIEW.md) 

## Abstract

TicTacToeOverLan is built upon a modular architecture designed to enforce separation of concerns in the client.
Each subsystem handles its specific data, and is managed by the `GameClient` controller. The core design isolates game rules, network communication and ui rendering into independent subsystems.

The architecture was inspired by how minecraft handles its singleplayer worlds and ui elements.


## File Structure

```text
TicTacToeOverLan/
├── src/
│   ├── client/
│   │   ├── ui/
│   │   │   ├── screens/
│   │   │   │   ├── ActiveGameScreen.cpp
│   │   │   │   ├── ActiveGameScreen.h
│   │   │   │   ├── GameRoomScreen.cpp
│   │   │   │   ├── GameRoomScreen.h
│   │   │   │   ├── MainMenuScreen.cpp
│   │   │   │   ├── MainMenuScreen.h
│   │   │   │   ├── ReplayGameScreen.cpp
│   │   │   │   └── ReplayGameScreen.h
│   │   │   ├── widgets/
│   │   │   │   ├── ButtonWidget.cpp
│   │   │   │   ├── ButtonWidget.h
│   │   │   │   ├── TextFieldWidget.cpp
│   │   │   │   ├── TextFieldWidget.h
│   │   │   │   └── Widget.h
│   │   │   ├── BoardRenderer.cpp
│   │   │   ├── BoardRenderer.h
│   │   │   ├── DebugOverlay.cpp
│   │   │   ├── DebugOverlay.h
│   │   │   ├── DrawUtils.h
│   │   │   └── Screen.h
│   │   ├── ClientGameState.h
│   │   ├── ClientNetworkHandler.cpp
│   │   ├── ClientNetworkHandler.h
│   │   ├── GameClient.cpp
│   │   ├── GameClient.h
│   │   ├── NetworkManager.cpp
│   │   ├── NetworkManager.h
│   │   ├── ReplayManager.cpp
│   │   └── ReplayManager.h
│   ├── common/
│   │   ├── DebugUtils.h
│   │   ├── GameDefinitions.h
│   │   ├── LongLongRollingAverage.cpp
│   │   ├── LongLongRollingAverage.h
│   │   ├── NetworkProtocol.h
│   │   ├── RollingAverage.h
│   │   └── Utils.h
│   ├── server/
│   │   ├── ClientContext.h
│   │   ├── InternalGameServer.cpp
│   │   ├── InternalGameServer.h
│   │   ├── ServerUtils.cpp
│   │   ├── ServerUtils.h
│   │   ├── WinValidator.cpp
│   │   └── WinValidator.h
│   └── main.cpp
├── CMakeLists.txt
├── Project_Overview.md
├── README.md
└── STRUCTURE_OVERVIEW.md
```

## Details

#### /TicTacToeOverLan/src/main.cpp

Launches the GameClient object.

### TicTacToeOverLan/src/client

#### /GameClient.cpp .h

The main Client class acting as the controller between other subsystems.
Handles initialization, the main game loop. Also serves as a Screen manager.
The main loop runs `handleInput`, `update`, `render` methods in sequence, cascading the events into the active screen.

Also handles the InternalServer thread startup ensuring that on destruction it disconnects cleanly.

Builds callbacks required for each screen to run.

#### /ClientGameState.h

The state object, contains the current local player, board data states.

#### /ClientNetworkHandler.cpp .h

Handles the top level client ↔ server communication. Polls the `NetworkManager` for incoming packets and updates the GameState accordingly.
Responsible for constructing packets on request from the GameClient controller.

#### /NetworkManager.cpp .h

Responsible for low level connection handling. Establishing connection using winsock2, parsing packets into bytes and sending them over.
Listens on the open port, then parses packets into object packets according to the `NetworkProtocol.h` and reports them to the `ClientNetworkHandler`.

#### /ReplayManager.cpp .h

Handles saving, loading, and listing replays. Replays are packed in binary blobs to avoid parsing issues.
Replay files are serialized ClientState objects. We aren't launching separate threads for saving as the files are tiny, so it's not a performance concern.

### TicTacToeOverLan/src/client/ui

Contains all UI components and Screens.

#### /Screen.h

The abstract Screen class. Holds the map of widgets for each screen.

When each screen is created it instantiates their widgets in the `initWidgets` once.
Then on each `handleEvent`, `update`, `render` the calls cascade into the widgets, and get processed accordingly.

If a class overrides any of the methods inside the Screen besides `initWidgets` the super class method should be called as well.

#### /Screens/MainMenuScreen.cpp .h

Contains the widgets and ui logic for the MainMenu.
Utilizes 3 callbacks: `onConnectRequested`, `onHostToggle`, `onPlayReplayRequested`.
Called on corresponding button presses.

#### /Screens/GameRoomScreen.cpp .h

Contains the widgets and ui logic for the Game Room.
Utilizes 3 callbacks: `onStartGameRequested`, `onDisconnectRequested`, `onSettingsUpdateRequested`.
Called on corresponding button presses.

`onDisconnectRequested` is available to all players inside the game room. The other two buttons are accessible only to the host. They allow them to update the settings of the game or start it.

#### /Screens/ActiveGameScreen.cpp .h
Contains the widgets and ui logic for the Active Game.
Utilizes 4 callbacks: `onStartGameRequested`, `onBackToGameRoomRequested`, `onSendMoveRequested`, `onSaveReplayRequested`.
Called on corresponding button presses.

`onStartGameRequested` and `onBackToGameRoomRequested` are only available to the host after a game ends.

Board Game rendering is handled by a `BoardRenderer` but it could be easily converted into a Widget component.
Other board related actions like highlighting the hovered square or sending a move request are handled be their respective callbacks.

#### /Screens/ReplayGameScreen.cpp .h

Contains the widgets and ui logic for playing back a game replay.
After loading a replay form a file, its data gets passed into the screen object for playback. It rebuilds the ClientState object as it looked during the game. and renders the board from the newly build fake ClientState.

On each `Prev` or `Next` button press we rebuild the whole game sequence up to the current move index, as the games are tiny, the performance doesn't concern us here. And it removes any desync or incorrect state issues from the equation.

#### /Widget.h

The abstract widget class representing a UI element.

The Widget class provides the interface for all UI components, managing visibility states, activity states, and the core game loop methods (event handling, updating, and rendering).

Each child class extending this contains a builder for easier button creation. The builders already hold the default values, so using a builder only values that have to be changed need to be specified.

#### /Widgets/ButtonWidget.cpp .h

A Widget implementation representing a clickable button.
Handles visual states (Idle, Hover, Active, Inactive) and executes a callback when clicked.

All instances should be created via the dedicated ButtonBuilder acquired from `ButtonWidget::builder`.

#### /Widgets/TextFieldWidget.cpp .h

A Widget allowing user text input.

Handles focus states (clicking to activate), keyboard events (typing, backspace), and cursor blinking animation.

All instances should be created via the dedicated TextFieldBuilder acquired from `TextFieldWidget::builder`.

#### /DebugOverlay.cpp .h 

A debug overlay shown by pressing F3. It shows misc data like ClientStates or if the user is hosting an internal server it shows server specific data like servers status, tick count, `RollingAverage` tick times and the authoritative game settings.

#### /DrawUtils.h

A helper class containing methods for aligning text objects.


### TicTacToeOverLan/src/common

Contains common elements for both the client and server, like: game definitions, the network protocol, and utility classes.

#### /resources/ 

This directory contains the bundled font and process icon. This allows for a single binary to work anywhere in the target operating system without an additional resources' folder.

Do not open these files unless necessary they are huge 17k lines of raw bytes, and some software may struggle with processing them.

#### /GameDefinitions.h

Contains the game structs like `PieceType`, `FinishReason`, `Player`, `BoardSquare`, `Move`, `BoardData`.

Also contains game limits: `MAX_BOARD_SIZE` and `MAX_WIN_CONDITION_LENGTH`.

#### /NetworkProtocol.h

Contains the packet structs. Utilizes the `pack` macro so that the compiler doesn't mess with the padding and structure of how each byte is placed.

Each packet is sent with a `PacketHeader` that specifies the incoming packet type, and it's size.

BoardData and the board itself get flattened into a 1d array before transmission.

#### /Utils.h

Helper class for both the client and server. 

Contains parsing logic using regex for the server ip and port. 

Holds the predefined colors for the UI and debug messages.

And methods for parsing enums into strings, because for some reason it has to be done manually in cpp(Where are reflections? I think they were added in cpp26).

#### /DebugUtils.h

Contains more methods for parsing enums into strings mainly for the `DebugOverlay`.

#### /RollingAverage.h

Interface for calculating moving statistics over a stream of values.

Primarily used for performance telemetry, such as server tick rates over a specific window of time.

#### /LongLongRollingAverage.cpp .h

A thread-safe implementation of RollingAverage for `long long` integer types. 

Uses a deque to maintain a sliding window of the most recent samples.

This implementation is  designed for timing values in nanoseconds stored as `long long`.


### TicTacToeOverLan/src/server

#### /InternalGameServer.cpp .h

The authoritative server logic for the game.

Runs on a dedicated thread hosted by one of the clients.

Responsibilities include:
1. Accepting new connections.
2. Managing the main game loop.
3. Enforcing game rules and state synchronization.
4. Broadcasting updates to all connected clients.

#### /ClientContext.h

Represents a connected client within the InternalGameServer.

Holds the raw socket, buffering for network streams, and player-specific metadata.

Unlike the `Player` struct, this struct manages the connection lifecycle and server-specific state.

#### /ServerUtils.cpp .h

Contains helper methods specific for the server logic like parsing a clientContext back into a player struct for transmission.

#### /WinValidator.cpp .h

Logic for detecting victory conditions on the board.

Uses a raycasting algorithm to count consecutive pieces surrounding a newly placed token.
