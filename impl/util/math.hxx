#pragma once

namespace Internal::Math
{
    static inline float RadToDeg(float r) { return r * (180.0f / 3.14159265358979323846f); }

    static inline SDK::FRotator RotFromDirection(const SDK::FVector& dir)
    {
        if (dir.X == 0 && dir.Y == 0 && dir.Z == 0)
            return { 0.0f, 0.0f, 0.0f };

        const float yaw = std::atan2f(dir.Y, dir.X);
        const float horiz = std::sqrtf(dir.X * dir.X + dir.Y * dir.Y);
        const float pitch = std::atan2f(dir.Z, horiz);

        return { RadToDeg(pitch), RadToDeg(yaw), 0.0f };
    }
}