#include <cmath>

namespace werse::math {

struct Vec3 { float x, y, z; };
struct Vec2 { float x, y; bool valid; };

Vec2 world_to_screen(const Vec3& pos, const float m[16], int width, int height) {
    float clip_x = pos.x * m[0] + pos.y * m[4] + pos.z * m[8]  + m[12];
    float clip_y = pos.x * m[1] + pos.y * m[5] + pos.z * m[9]  + m[13];
    float clip_w = pos.x * m[3] + pos.y * m[7] + pos.z * m[11] + m[15];

    if (!std::isfinite(clip_w) || clip_w < 0.001f) {
        return {0.f, 0.f, false};
    }

    float sx = (width * 0.5f) * (1.0f + (clip_x / clip_w));
    float sy = (height * 0.5f) * (1.0f - (clip_y / clip_w));
    return {sx, sy, true};
}

} // namespace werse::math
