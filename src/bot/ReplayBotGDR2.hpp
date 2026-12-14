#pragma once
#include <cstdint>
#include <string>
#include <vector>

namespace eclipse::bot {
    struct InputFrame {
        uint64_t frame;
        bool down;
        bool player2;
        uint8_t button;
    };

    struct MacroGDR2 {
        std::string name;
        std::string levelName;
        double tps = 240;
        std::vector<InputFrame> inputs;

        // v1.10.2: Auto-disable Superb Input Precision & CBF during playback
        bool requiresFrameLock() const { return !inputs.empty(); }
    };
}
