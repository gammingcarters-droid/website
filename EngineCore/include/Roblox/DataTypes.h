#pragma once
#include <cmath>
#include <string>
#include <format>

namespace Roblox {

struct Vector3 {
    float x, y, z;
    Vector3(float x=0,float y=0,float z=0): x(x), y(y), z(z) {}
    static const Vector3 zero, one, up, down, right, left, forward, back;
    float Magnitude() const { return std::sqrt(x*x+y*y+z*z); }
    Vector3 Normalized() const { float m=Magnitude(); if(m==0) return Vector3(); return Vector3(x/m,y/m,z/m); }
    Vector3 Cross(const Vector3& o) const { return Vector3(y*o.z-z*o.y, z*o.x-x*o.z, x*o.y-y*o.x); }
    float Dot(const Vector3& o) const { return x*o.x+y*o.y+z*o.z; }
    Vector3 operator+(const Vector3& o) const { return Vector3(x+o.x,y+o.y,z+o.z); }
    Vector3 operator-(const Vector3& o) const { return Vector3(x-o.x,y-o.y,z-o.z); }
    Vector3 operator*(float s) const { return Vector3(x*s,y*s,z*s); }
    Vector3 operator/(float s) const { return Vector3(x/s,y/s,z/s); }
    bool operator==(const Vector3& o) const { return x==o.x&&y==o.y&&z==o.z; }
    std::string ToString() const { return std::format("{{{}, {}, {}}}", x, y, z); }
};

struct Vector2 {
    float x, y;
    Vector2(float x=0,float y=0): x(x), y(y) {}
};

struct Color3 {
    float r, g, b;
    Color3(float r=0,float g=0,float b=0): r(r),g(g),b(b) {}
    static Color3 fromRGB(int r,int g,int b){ return Color3(r/255.f,g/255.f,b/255.f); }
    static const Color3 white, black, red, green, blue;
};

struct UDim {
    float Scale; int Offset;
    UDim(float s=0,int o=0): Scale(s), Offset(o) {}
};

struct UDim2 {
    UDim X, Y;
    UDim2(): X(),Y() {}
    UDim2(UDim x, UDim y): X(x),Y(y) {}
    UDim2(float xs,int xo,float ys,int yo): X(xs,xo),Y(ys,yo) {}
};

}
