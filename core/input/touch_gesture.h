#pragma once

#include <algorithm>
#include <array>
#include <cmath>

namespace core::touch {

// Touch gestures follow the Windows touch language: drag scrolls content,
// double-tap selects a word, and press-and-hold either opens the context menu
// (release without movement) or drags out a selection. Slop is in DIPs.
inline constexpr double kSlopDip = 8.0;
inline constexpr double kLongPressSeconds = 0.5;

inline double slopPixels(float dpiScale) {
    return kSlopDip * std::max(1.0, static_cast<double>(dpiScale));
}

inline double distance(double dx, double dy) {
    return std::sqrt(dx * dx + dy * dy);
}

inline bool withinSlop(double dx, double dy, double slop) {
    return distance(dx, dy) <= slop;
}

enum class Gesture {
    Pending,
    Pan,
    Select
};

inline Gesture decideMove(bool doubleTapCandidate, double dx, double dy, double slop) {
    if (withinSlop(dx, dy, slop)) {
        return Gesture::Pending;
    }
    return doubleTapCandidate ? Gesture::Select : Gesture::Pan;
}

struct VelocityTracker {
    struct Sample {
        double time = 0.0;
        double x = 0.0;
        double y = 0.0;
    };

    static constexpr std::size_t kCapacity = 8;
    static constexpr double kHorizonSeconds = 0.12;

    std::array<Sample, kCapacity> samples{};
    std::size_t count = 0;

    void reset() {
        count = 0;
    }

    void add(double time, double x, double y) {
        if (count > 0 && time <= samples[(count - 1) % kCapacity].time) {
            samples[(count - 1) % kCapacity] = {time, x, y};
            return;
        }
        samples[count % kCapacity] = {time, x, y};
        ++count;
        if (count > kCapacity) {
            count = kCapacity;
        }
    }

    // Returns the average velocity over the recent window ending at the last
    // sample. A paused finger (no recent movement) reports zero.
    void velocity(double now, double& vx, double& vy) const {
        vx = 0.0;
        vy = 0.0;
        if (count == 0) {
            return;
        }
        const Sample& last = samples[(count - 1) % kCapacity];
        if (now - last.time > kHorizonSeconds) {
            return;
        }
        std::size_t first = count - 1;
        while (first > 0 && last.time - samples[(first - 1) % kCapacity].time <= kHorizonSeconds) {
            --first;
        }
        const Sample& start = samples[first % kCapacity];
        const double dt = last.time - start.time;
        if (dt < 0.008) {
            return;
        }
        vx = (last.x - start.x) / dt;
        vy = (last.y - start.y) / dt;
    }
};

struct FlingStep {
    double dx = 0.0;
    double dy = 0.0;
    double vx = 0.0;
    double vy = 0.0;
    bool active = false;
};

inline constexpr double kFlingFriction = 8.0;
inline constexpr double kFlingStopVelocity = 30.0;
inline constexpr double kFlingMaxVelocity = 6000.0;

// Exponential decay matching the runtime scroll inertia model. Returns the
// displacement for this tick and the decayed velocity for the next one.
inline FlingStep advanceFling(double vx, double vy, double dt) {
    const double speed = distance(vx, vy);
    if (speed <= kFlingStopVelocity) {
        return {};
    }
    if (speed > kFlingMaxVelocity) {
        const double scale = kFlingMaxVelocity / speed;
        vx *= scale;
        vy *= scale;
    }
    const double step = std::clamp(dt, 0.0, 1.0 / 20.0);
    if (step <= 0.0) {
        return {0.0, 0.0, vx, vy, true};
    }
    const double decay = std::exp(-kFlingFriction * step);
    const double factor = (1.0 - decay) / kFlingFriction;
    double nextVx = vx * decay;
    double nextVy = vy * decay;
    const bool active = distance(nextVx, nextVy) > kFlingStopVelocity;
    if (!active) {
        nextVx = 0.0;
        nextVy = 0.0;
    }
    return {vx * factor, vy * factor, nextVx, nextVy, active};
}

} // namespace core::touch
