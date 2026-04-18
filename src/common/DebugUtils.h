#ifndef TICTACTOEOVERLAN_DEBUGUTILS_H
#define TICTACTOEOVERLAN_DEBUGUTILS_H
#include "../client/ClientNetworkHandler.h"

class DebugUtils {
public:
    /**
     * @brief Converts a ConnectionPhase enum value to a human-readable string.
     *
     * @param conPhase The enum value to convert
     * @return A string representation
     */
    constexpr const static char *connectionPhaseToString(const ConnectionPhase conPhase) {
        switch (conPhase) {
            case ConnectionPhase::DISCONNECTED: return "[0] Disconnected";
            case ConnectionPhase::ESTABLISHING: return "[1] Establishing";
            case ConnectionPhase::ESTABLISHED: return "[2] Established";
            default: return "[-1] Disconnected";
        }
    }

    /**
     * @brief Converts a SetupPhase enum value to a human-readable string.
     *
     * @param setupPhase The enum value to convert
     * @return A string representation
     */
    constexpr const static char *setupPhaseToString(const SetupPhase setupPhase) {
        switch (setupPhase) {
            case SetupPhase::DISCONNECTED: return "[0] Disconnected";
            case SetupPhase::CONN_ESTABLISHED: return "[1] Conn_Established";
            case SetupPhase::SETTING_UP: return "[2] Setting Up";
            case SetupPhase::CONNECTED: return "[3] Connected";
            default: return "[-1] Disconnected";
        }
    }

    /**
     * @brief Converts a FinishReason enum value to a human-readable string.
     *
     * @param finishReason The enum value to convert
     * @return A string representation
     */
    constexpr const static char *finishReasonToString(const FinishReason finishReason) {
        switch (finishReason) {
            case FinishReason::NONE: return "[0] None";
            case FinishReason::PLAYER_WIN: return "[1] Player Win";
            case FinishReason::PLAYER_DISCONNECT: return "[2] Player Disconnect";
            case FinishReason::OTHER: return "[3] Other";
            default: return "[-1] None";
        }
    }
};

#endif //TICTACTOEOVERLAN_DEBUGUTILS_H