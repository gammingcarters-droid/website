#pragma once
#include "Roblox/DataTypes.h"
#include <array>

namespace Roblox {

struct CFrame {
    // 3x3 rotation matrix (row-major storage) + position
    std::array<float,9> rot{};
    Vector3 position;
    CFrame(): rot{1,0,0, 0,1,0, 0,0,1}, position() {}
    CFrame(const Vector3& pos): rot{1,0,0,0,1,0,0,0,1}, position(pos) {}
    CFrame(const Vector3& pos, const Vector3& lookAt);
    static CFrame fromMatrix(const Vector3& pos, const Vector3& vX, const Vector3& vY, const Vector3& vZ);
    Vector3 GetLookVector() const { return Vector3(rot[2], rot[5], rot[8]); }
    Vector3 GetRightVector() const { return Vector3(rot[0], rot[3], rot[6]); }
    Vector3 GetUpVector() const { return Vector3(rot[1], rot[4], rot[7]); }
    CFrame Inverse() const;
    CFrame operator*(const CFrame& o) const;
    Vector3 operator*(const Vector3& v) const;
    CFrame Lerp(const CFrame& goal, float alpha) const;
    static CFrame LookAt(const Vector3& pos, const Vector3& target);
};

}
