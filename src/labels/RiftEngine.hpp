#pragma once
#include <string>
#include <unordered_map>

// Default active labels exported from Eclipse VIP Web Studio:
// FPS / TPS: "FPS: {fps} · TPS: {tps}"
// CPS Label: "CPS: {cps}"
// Noclip Accuracy: "Accuracy: {accuracy} ({deaths} deaths)"
// Attempts: "Attempt {attempts} · Total {totalAttempts}"
// Velocity (blocks/s): "Vx {playerXVelocity} · Vy {playerYVelocity} b/s"
// Globed Status: "Globed: {globed.playersOnLevel} online · {globed.ping}ms"

namespace eclipse::rift {
    struct Context {
        double fps = 240.0;
        double tps = 240.0;
        int cps = 0;
        double accuracy = 100.0;
        int deaths = 0;
        int attempts = 1;
        int totalAttempts = 1;
        double percentage = 0.0;
        double playerXVelocity = 0.0;
        double playerYVelocity = 0.0;
        bool isHolding = false;
        bool isHoldingLeft = false;
        bool isHoldingRight = false;
        bool isPlayer2Holding = false;
        bool noShortNumbers = false;
    };
}
