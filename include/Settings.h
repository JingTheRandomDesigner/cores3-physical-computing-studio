#pragma once
namespace lab {
constexpr float strength = 0.016f;   // Tilt force. Try 0.010 or 0.024.
constexpr float retention = 0.985f;  // Velocity retained per step. Try 0.95.
constexpr float smoothing = 0.22f;   // Fraction of new input each frame.
constexpr float deadBand = 0.035f;   // Fraction of 1 g ignored near level.
constexpr int stepsPerFrame = 3;     // Keep fixed while comparing materials.
constexpr unsigned frameMs = 33;     // Target interval, not a measured rate.
static_assert(retention > 0 && retention < 1, "Use a retention between 0 and 1");
static_assert(smoothing > 0 && smoothing <= 1, "Invalid smoothing");
static_assert(strength > 0 && strength <= 0.25f, "Keep force bounded");
}
