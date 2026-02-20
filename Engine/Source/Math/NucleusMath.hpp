#pragma once

/**
 * NucleusMath.hpp
 * A complete, high-performance C++20 mathematics library for the Nucleus Game Engine.
 *
 * Features:
 *  - Vec2, Vec3, Vec4 (float & double templated)
 *  - Mat2, Mat3, Mat4 (column-major, GPU-ready)
 *  - Quaternion
 *  - Transform (TRS)
 *  - Plane, Ray, AABB, Sphere, Frustum
 *  - Scalar utilities & constants
 *  - Noise (Value, Perlin)
 *  - Color (RGBA float)
 *  - Interpolation helpers (lerp, slerp, smoothstep, bezier, ...)
 *  - Random (PCG32)
 *
 * Usage:  #include "NucleusMath.hpp"
 *         using namespace Nucleus::Math;
 */

#include <cmath>
#include <cstdint>
#include <cstring>
#include <algorithm>
#include <limits>
#include <array>
#include <span>
#include <concepts>
#include <type_traits>
#include <cassert>
#include <string>
#include <format>

namespace Nucleus::Math {

// ============================================================
// Concepts
// ============================================================
template<typename T> concept Scalar   = std::is_floating_point_v<T> || std::is_integral_v<T>;
template<typename T> concept Floating = std::is_floating_point_v<T>;

// ============================================================
// Constants
// ============================================================
namespace Constants {
    template<Floating T = float>
    inline constexpr T Pi        = T(3.14159265358979323846264338327950288);
    template<Floating T = float>
    inline constexpr T TwoPi     = T(6.28318530717958647692528676655900576);
    template<Floating T = float>
    inline constexpr T HalfPi    = T(1.57079632679489661923132169163975144);
    template<Floating T = float>
    inline constexpr T InvPi     = T(0.31830988618379067153776716941309453);
    template<Floating T = float>
    inline constexpr T Sqrt2     = T(1.41421356237309504880168872420969808);
    template<Floating T = float>
    inline constexpr T Sqrt3     = T(1.73205080756887729352744634150587237);
    template<Floating T = float>
    inline constexpr T E         = T(2.71828182845904523536028747135266250);
    template<Floating T = float>
    inline constexpr T GoldenRatio = T(1.61803398874989484820458683436563812);
    template<Floating T = float>
    inline constexpr T Epsilon   = std::numeric_limits<T>::epsilon();
    template<Floating T = float>
    inline constexpr T Infinity  = std::numeric_limits<T>::infinity();
    template<Floating T = float>
    inline constexpr T DegToRad  = Pi<T> / T(180);
    template<Floating T = float>
    inline constexpr T RadToDeg  = T(180) / Pi<T>;
}

// ============================================================
// Scalar Utilities
// ============================================================
template<Floating T> [[nodiscard]] constexpr T ToRadians(T deg) noexcept { return deg * Constants::DegToRad<T>; }
template<Floating T> [[nodiscard]] constexpr T ToDegrees(T rad) noexcept { return rad * Constants::RadToDeg<T>; }

template<Scalar T>   [[nodiscard]] constexpr T Abs(T v)                       noexcept { return v < T(0) ? -v : v; }
template<Scalar T>   [[nodiscard]] constexpr T Min(T a, T b)                  noexcept { return a < b ? a : b; }
template<Scalar T>   [[nodiscard]] constexpr T Max(T a, T b)                  noexcept { return a > b ? a : b; }
template<Scalar T>   [[nodiscard]] constexpr T Clamp(T v, T lo, T hi)         noexcept { return Min(Max(v, lo), hi); }
template<Scalar T>   [[nodiscard]] constexpr T Saturate(T v)                  noexcept { return Clamp(v, T(0), T(1)); }
template<Scalar T>   [[nodiscard]] constexpr T Sign(T v)                      noexcept { return (T(0) < v) - (v < T(0)); }
template<Floating T> [[nodiscard]] constexpr T Frac(T v)                      noexcept { return v - std::floor(v); }
template<Floating T> [[nodiscard]] constexpr T Mod(T a, T b)                  noexcept { return a - b * std::floor(a / b); }
template<Floating T> [[nodiscard]] constexpr T Step(T edge, T x)              noexcept { return x < edge ? T(0) : T(1); }
template<Floating T> [[nodiscard]] constexpr T Smoothstep(T lo, T hi, T x)   noexcept {
    T t = Saturate((x - lo) / (hi - lo));
    return t * t * (T(3) - T(2) * t);
}
template<Floating T> [[nodiscard]] constexpr T Smootherstep(T lo, T hi, T x) noexcept {
    T t = Saturate((x - lo) / (hi - lo));
    return t * t * t * (t * (t * T(6) - T(15)) + T(10));
}
template<Floating T> [[nodiscard]] constexpr T Lerp(T a, T b, T t)           noexcept { return a + t * (b - a); }
template<Floating T> [[nodiscard]] constexpr T InvLerp(T a, T b, T v)        noexcept { return (v - a) / (b - a); }
template<Floating T> [[nodiscard]] constexpr T Remap(T iLo, T iHi, T oLo, T oHi, T v) noexcept {
    return Lerp(oLo, oHi, InvLerp(iLo, iHi, v));
}
template<Floating T> [[nodiscard]] constexpr bool NearlyEqual(T a, T b, T eps = Constants::Epsilon<T> * T(100)) noexcept {
    return Abs(a - b) <= eps;
}
template<Floating T> [[nodiscard]] constexpr T Pow2(T v) noexcept { return v * v; }
template<Floating T> [[nodiscard]] constexpr T Pow3(T v) noexcept { return v * v * v; }
template<Floating T> [[nodiscard]] constexpr bool IsPowerOfTwo(uint64_t v) noexcept { return v && !(v & (v - 1)); }
[[nodiscard]] inline constexpr uint32_t NextPowerOfTwo(uint32_t v) noexcept {
    --v; v|=v>>1; v|=v>>2; v|=v>>4; v|=v>>8; v|=v>>16; return ++v;
}

// ============================================================
// Vec2
// ============================================================
template<Floating T>
struct Vec2 {
    T x{}, y{};

    constexpr Vec2() noexcept = default;
    constexpr Vec2(T x, T y) noexcept : x(x), y(y) {}
    explicit constexpr Vec2(T s) noexcept : x(s), y(s) {}

    static constexpr Vec2 Zero()  noexcept { return {T(0), T(0)}; }
    static constexpr Vec2 One()   noexcept { return {T(1), T(1)}; }
    static constexpr Vec2 UnitX() noexcept { return {T(1), T(0)}; }
    static constexpr Vec2 UnitY() noexcept { return {T(0), T(1)}; }

    [[nodiscard]] constexpr T  operator[](int i) const noexcept { return (&x)[i]; }
    [[nodiscard]] constexpr T& operator[](int i)       noexcept { return (&x)[i]; }

    [[nodiscard]] constexpr Vec2 operator+(Vec2 o) const noexcept { return {x+o.x, y+o.y}; }
    [[nodiscard]] constexpr Vec2 operator-(Vec2 o) const noexcept { return {x-o.x, y-o.y}; }
    [[nodiscard]] constexpr Vec2 operator*(Vec2 o) const noexcept { return {x*o.x, y*o.y}; }
    [[nodiscard]] constexpr Vec2 operator/(Vec2 o) const noexcept { return {x/o.x, y/o.y}; }
    [[nodiscard]] constexpr Vec2 operator*(T s)    const noexcept { return {x*s, y*s}; }
    [[nodiscard]] constexpr Vec2 operator/(T s)    const noexcept { return {x/s, y/s}; }
    [[nodiscard]] constexpr Vec2 operator-()       const noexcept { return {-x, -y}; }
    constexpr Vec2& operator+=(Vec2 o) noexcept { x+=o.x; y+=o.y; return *this; }
    constexpr Vec2& operator-=(Vec2 o) noexcept { x-=o.x; y-=o.y; return *this; }
    constexpr Vec2& operator*=(T s)    noexcept { x*=s;   y*=s;   return *this; }
    constexpr Vec2& operator/=(T s)    noexcept { x/=s;   y/=s;   return *this; }
    [[nodiscard]] constexpr bool operator==(Vec2 o) const noexcept { return x==o.x && y==o.y; }
    [[nodiscard]] constexpr bool operator!=(Vec2 o) const noexcept { return !(*this==o); }

    [[nodiscard]] constexpr T    Dot(Vec2 o)    const noexcept { return x*o.x + y*o.y; }
    [[nodiscard]] constexpr T    Cross(Vec2 o)  const noexcept { return x*o.y - y*o.x; }
    [[nodiscard]] constexpr T    LengthSq()     const noexcept { return x*x + y*y; }
    [[nodiscard]] T              Length()        const noexcept { return std::sqrt(LengthSq()); }
    [[nodiscard]] Vec2           Normalized()    const noexcept { T l = Length(); return l > T(0) ? *this/l : Zero(); }
    [[nodiscard]] constexpr Vec2 Perpendicular() const noexcept { return {-y, x}; }
    [[nodiscard]] constexpr Vec2 Abs()           const noexcept { return {Math::Abs(x), Math::Abs(y)}; }
    [[nodiscard]] constexpr Vec2 Min(Vec2 o)     const noexcept { return {Math::Min(x,o.x), Math::Min(y,o.y)}; }
    [[nodiscard]] constexpr Vec2 Max(Vec2 o)     const noexcept { return {Math::Max(x,o.x), Math::Max(y,o.y)}; }
    [[nodiscard]] T              Angle()          const noexcept { return std::atan2(y, x); }
    [[nodiscard]] T              AngleTo(Vec2 o)  const noexcept { return std::atan2(Cross(o), Dot(o)); }

    [[nodiscard]] std::string ToString() const { return std::format("Vec2({:.4f}, {:.4f})", x, y); }
};

template<Floating T> [[nodiscard]] constexpr Vec2<T> operator*(T s, Vec2<T> v) noexcept { return v * s; }
template<Floating T> [[nodiscard]] Vec2<T> Lerp(Vec2<T> a, Vec2<T> b, T t) noexcept { return a + (b-a)*t; }
template<Floating T> [[nodiscard]] Vec2<T> Reflect(Vec2<T> v, Vec2<T> n)    noexcept { return v - n * (T(2)*v.Dot(n)); }

using Vec2f = Vec2<float>;
using Vec2d = Vec2<double>;

// ============================================================
// Vec3
// ============================================================
template<Floating T>
struct Vec3 {
    T x{}, y{}, z{};

    constexpr Vec3() noexcept = default;
    constexpr Vec3(T x, T y, T z) noexcept : x(x), y(y), z(z) {}
    explicit constexpr Vec3(T s) noexcept : x(s), y(s), z(s) {}
    constexpr Vec3(Vec2<T> v, T z = T(0)) noexcept : x(v.x), y(v.y), z(z) {}

    static constexpr Vec3 Zero()    noexcept { return {T(0), T(0), T(0)}; }
    static constexpr Vec3 One()     noexcept { return {T(1), T(1), T(1)}; }
    static constexpr Vec3 UnitX()   noexcept { return {T(1), T(0), T(0)}; }
    static constexpr Vec3 UnitY()   noexcept { return {T(0), T(1), T(0)}; }
    static constexpr Vec3 UnitZ()   noexcept { return {T(0), T(0), T(1)}; }
    static constexpr Vec3 Right()   noexcept { return UnitX(); }
    static constexpr Vec3 Up()      noexcept { return UnitY(); }
    static constexpr Vec3 Forward() noexcept { return {T(0), T(0), T(-1)}; }

    [[nodiscard]] constexpr T  operator[](int i) const noexcept { return (&x)[i]; }
    [[nodiscard]] constexpr T& operator[](int i)       noexcept { return (&x)[i]; }

    [[nodiscard]] constexpr Vec3 operator+(Vec3 o) const noexcept { return {x+o.x, y+o.y, z+o.z}; }
    [[nodiscard]] constexpr Vec3 operator-(Vec3 o) const noexcept { return {x-o.x, y-o.y, z-o.z}; }
    [[nodiscard]] constexpr Vec3 operator*(Vec3 o) const noexcept { return {x*o.x, y*o.y, z*o.z}; }
    [[nodiscard]] constexpr Vec3 operator/(Vec3 o) const noexcept { return {x/o.x, y/o.y, z/o.z}; }
    [[nodiscard]] constexpr Vec3 operator*(T s)    const noexcept { return {x*s, y*s, z*s}; }
    [[nodiscard]] constexpr Vec3 operator/(T s)    const noexcept { T inv=T(1)/s; return {x*inv, y*inv, z*inv}; }
    [[nodiscard]] constexpr Vec3 operator-()       const noexcept { return {-x, -y, -z}; }
    constexpr Vec3& operator+=(Vec3 o) noexcept { x+=o.x; y+=o.y; z+=o.z; return *this; }
    constexpr Vec3& operator-=(Vec3 o) noexcept { x-=o.x; y-=o.y; z-=o.z; return *this; }
    constexpr Vec3& operator*=(T s)    noexcept { x*=s;   y*=s;   z*=s;   return *this; }
    constexpr Vec3& operator/=(T s)    noexcept { T inv=T(1)/s; x*=inv; y*=inv; z*=inv; return *this; }
    [[nodiscard]] constexpr bool operator==(Vec3 o) const noexcept { return x==o.x && y==o.y && z==o.z; }
    [[nodiscard]] constexpr bool operator!=(Vec3 o) const noexcept { return !(*this==o); }

    [[nodiscard]] constexpr T    Dot(Vec3 o)      const noexcept { return x*o.x + y*o.y + z*o.z; }
    [[nodiscard]] constexpr Vec3 Cross(Vec3 o)    const noexcept {
        return { y*o.z - z*o.y, z*o.x - x*o.z, x*o.y - y*o.x };
    }
    [[nodiscard]] constexpr T    LengthSq()       const noexcept { return x*x + y*y + z*z; }
    [[nodiscard]] T              Length()           const noexcept { return std::sqrt(LengthSq()); }
    [[nodiscard]] Vec3           Normalized()       const noexcept { T l = Length(); return l > T(0) ? *this/l : Zero(); }
    [[nodiscard]] constexpr Vec3 Abs()             const noexcept { return {Math::Abs(x), Math::Abs(y), Math::Abs(z)}; }
    [[nodiscard]] constexpr Vec3 Min(Vec3 o)       const noexcept { return {Math::Min(x,o.x), Math::Min(y,o.y), Math::Min(z,o.z)}; }
    [[nodiscard]] constexpr Vec3 Max(Vec3 o)       const noexcept { return {Math::Max(x,o.x), Math::Max(y,o.y), Math::Max(z,o.z)}; }
    [[nodiscard]] constexpr Vec2<T> xy()           const noexcept { return {x, y}; }
    [[nodiscard]] constexpr Vec2<T> xz()           const noexcept { return {x, z}; }

    [[nodiscard]] std::string ToString() const { return std::format("Vec3({:.4f}, {:.4f}, {:.4f})", x, y, z); }
};

template<Floating T> [[nodiscard]] constexpr Vec3<T> operator*(T s, Vec3<T> v) noexcept { return v * s; }
template<Floating T> [[nodiscard]] Vec3<T> Lerp(Vec3<T> a, Vec3<T> b, T t) noexcept { return a + (b-a)*t; }
template<Floating T> [[nodiscard]] Vec3<T> Reflect(Vec3<T> v, Vec3<T> n) noexcept { return v - n*(T(2)*v.Dot(n)); }
template<Floating T> [[nodiscard]] Vec3<T> Refract(Vec3<T> v, Vec3<T> n, T eta) noexcept {
    T cosI = -v.Dot(n);
    T sinT2 = eta*eta*(T(1) - cosI*cosI);
    if (sinT2 > T(1)) return Vec3<T>::Zero();
    return v*eta + n*(eta*cosI - std::sqrt(T(1)-sinT2));
}
template<Floating T> [[nodiscard]] Vec3<T> Project(Vec3<T> v, Vec3<T> onto) noexcept {
    return onto * (v.Dot(onto) / onto.LengthSq());
}
template<Floating T> [[nodiscard]] Vec3<T> Reject(Vec3<T> v, Vec3<T> onto) noexcept { return v - Project(v, onto); }

using Vec3f = Vec3<float>;
using Vec3d = Vec3<double>;

// ============================================================
// Vec4
// ============================================================
template<Floating T>
struct Vec4 {
    T x{}, y{}, z{}, w{};

    constexpr Vec4() noexcept = default;
    constexpr Vec4(T x, T y, T z, T w) noexcept : x(x), y(y), z(z), w(w) {}
    explicit constexpr Vec4(T s) noexcept : x(s), y(s), z(s), w(s) {}
    constexpr Vec4(Vec3<T> v, T w = T(1)) noexcept : x(v.x), y(v.y), z(v.z), w(w) {}
    constexpr Vec4(Vec2<T> v, T z = T(0), T w = T(1)) noexcept : x(v.x), y(v.y), z(z), w(w) {}

    static constexpr Vec4 Zero()    noexcept { return {T(0), T(0), T(0), T(0)}; }
    static constexpr Vec4 One()     noexcept { return {T(1), T(1), T(1), T(1)}; }

    [[nodiscard]] constexpr T  operator[](int i) const noexcept { return (&x)[i]; }
    [[nodiscard]] constexpr T& operator[](int i)       noexcept { return (&x)[i]; }

    [[nodiscard]] constexpr Vec4 operator+(Vec4 o) const noexcept { return {x+o.x, y+o.y, z+o.z, w+o.w}; }
    [[nodiscard]] constexpr Vec4 operator-(Vec4 o) const noexcept { return {x-o.x, y-o.y, z-o.z, w-o.w}; }
    [[nodiscard]] constexpr Vec4 operator*(Vec4 o) const noexcept { return {x*o.x, y*o.y, z*o.z, w*o.w}; }
    [[nodiscard]] constexpr Vec4 operator*(T s)    const noexcept { return {x*s, y*s, z*s, w*s}; }
    [[nodiscard]] constexpr Vec4 operator/(T s)    const noexcept { T inv=T(1)/s; return {x*inv, y*inv, z*inv, w*inv}; }
    [[nodiscard]] constexpr Vec4 operator-()       const noexcept { return {-x,-y,-z,-w}; }
    constexpr Vec4& operator+=(Vec4 o) noexcept { x+=o.x; y+=o.y; z+=o.z; w+=o.w; return *this; }
    constexpr Vec4& operator-=(Vec4 o) noexcept { x-=o.x; y-=o.y; z-=o.z; w-=o.w; return *this; }
    constexpr Vec4& operator*=(T s)    noexcept { x*=s; y*=s; z*=s; w*=s; return *this; }
    [[nodiscard]] constexpr bool operator==(Vec4 o) const noexcept { return x==o.x&&y==o.y&&z==o.z&&w==o.w; }

    [[nodiscard]] constexpr T    Dot(Vec4 o)   const noexcept { return x*o.x + y*o.y + z*o.z + w*o.w; }
    [[nodiscard]] constexpr T    LengthSq()    const noexcept { return x*x + y*y + z*z + w*w; }
    [[nodiscard]] T              Length()       const noexcept { return std::sqrt(LengthSq()); }
    [[nodiscard]] Vec4           Normalized()   const noexcept { T l = Length(); return l > T(0) ? *this/l : Zero(); }
    [[nodiscard]] constexpr Vec3<T> xyz()       const noexcept { return {x, y, z}; }
    [[nodiscard]] constexpr Vec2<T> xy()        const noexcept { return {x, y}; }
    [[nodiscard]] Vec3<T> PerspDiv()            const noexcept { T iw = T(1)/w; return {x*iw, y*iw, z*iw}; }

    [[nodiscard]] std::string ToString() const { return std::format("Vec4({:.4f}, {:.4f}, {:.4f}, {:.4f})", x, y, z, w); }
};

template<Floating T> [[nodiscard]] constexpr Vec4<T> operator*(T s, Vec4<T> v) noexcept { return v * s; }
template<Floating T> [[nodiscard]] Vec4<T> Lerp(Vec4<T> a, Vec4<T> b, T t) noexcept { return a + (b-a)*t; }

using Vec4f = Vec4<float>;
using Vec4d = Vec4<double>;

// ============================================================
// Integer vectors (useful for grid coords, texels, etc.)
// ============================================================
struct IVec2 { int32_t x{}, y{}; };
struct IVec3 { int32_t x{}, y{}, z{}; };
struct UVec2 { uint32_t x{}, y{}; };
struct UVec3 { uint32_t x{}, y{}, z{}; };

// ============================================================
// Mat2
// ============================================================
template<Floating T>
struct Mat2 {
    // Column-major storage: col[0], col[1]
    Vec2<T> col[2]{};

    constexpr Mat2() noexcept : col{ Vec2<T>{T(1),T(0)}, Vec2<T>{T(0),T(1)} } {}
    constexpr Mat2(Vec2<T> c0, Vec2<T> c1) noexcept : col{c0, c1} {}
    constexpr Mat2(T m00, T m10, T m01, T m11) noexcept
        : col{ Vec2<T>{m00,m10}, Vec2<T>{m01,m11} } {}

    static constexpr Mat2 Identity() noexcept { return {}; }
    static constexpr Mat2 Zero()     noexcept { return {{T(0),T(0)},{T(0),T(0)}}; }
    static Mat2 Rotation(T angle) noexcept {
        T c = std::cos(angle), s = std::sin(angle);
        return { {c,s},{-s,c} };
    }
    static constexpr Mat2 Scale(T sx, T sy) noexcept { return {{sx,T(0)},{T(0),sy}}; }

    [[nodiscard]] constexpr Vec2<T>  operator[](int i) const noexcept { return col[i]; }
    [[nodiscard]] constexpr Vec2<T>& operator[](int i)       noexcept { return col[i]; }

    [[nodiscard]] constexpr Mat2 operator*(Mat2 o) const noexcept {
        return { (*this)*o.col[0], (*this)*o.col[1] };
    }
    [[nodiscard]] constexpr Vec2<T> operator*(Vec2<T> v) const noexcept {
        return { col[0].x*v.x + col[1].x*v.y,
                 col[0].y*v.x + col[1].y*v.y };
    }
    [[nodiscard]] constexpr T Determinant() const noexcept { return col[0].x*col[1].y - col[1].x*col[0].y; }
    [[nodiscard]] constexpr Mat2 Transposed() const noexcept {
        return { {col[0].x, col[1].x}, {col[0].y, col[1].y} };
    }
    [[nodiscard]] constexpr Mat2 Inverse() const noexcept {
        T d = Determinant();
        return Mat2{ col[1].y, -col[0].y, -col[1].x, col[0].x } * (T(1)/d);
    }
    [[nodiscard]] constexpr Mat2 operator*(T s) const noexcept {
        return { col[0]*s, col[1]*s };
    }
};
using Mat2f = Mat2<float>;
using Mat2d = Mat2<double>;

// ============================================================
// Mat3
// ============================================================
template<Floating T>
struct Mat3 {
    Vec3<T> col[3]{};

    constexpr Mat3() noexcept
        : col{ Vec3<T>{T(1),T(0),T(0)}, Vec3<T>{T(0),T(1),T(0)}, Vec3<T>{T(0),T(0),T(1)} } {}
    constexpr Mat3(Vec3<T> c0, Vec3<T> c1, Vec3<T> c2) noexcept : col{c0, c1, c2} {}

    static constexpr Mat3 Identity() noexcept { return {}; }
    static Mat3 RotationX(T a) noexcept {
        T c=std::cos(a), s=std::sin(a);
        return {{T(1),T(0),T(0)},{T(0),c,s},{T(0),-s,c}};
    }
    static Mat3 RotationY(T a) noexcept {
        T c=std::cos(a), s=std::sin(a);
        return {{c,T(0),-s},{T(0),T(1),T(0)},{s,T(0),c}};
    }
    static Mat3 RotationZ(T a) noexcept {
        T c=std::cos(a), s=std::sin(a);
        return {{c,s,T(0)},{-s,c,T(0)},{T(0),T(0),T(1)}};
    }
    static Mat3 RotationAxis(Vec3<T> axis, T angle) noexcept;  // defined after Quat
    static constexpr Mat3 Scale(T x, T y, T z) noexcept {
        return {{x,T(0),T(0)},{T(0),y,T(0)},{T(0),T(0),z}};
    }

    [[nodiscard]] constexpr Vec3<T>  operator[](int i) const noexcept { return col[i]; }
    [[nodiscard]] constexpr Vec3<T>& operator[](int i)       noexcept { return col[i]; }

    [[nodiscard]] constexpr Vec3<T> operator*(Vec3<T> v) const noexcept {
        return { col[0].x*v.x + col[1].x*v.y + col[2].x*v.z,
                 col[0].y*v.x + col[1].y*v.y + col[2].y*v.z,
                 col[0].z*v.x + col[1].z*v.y + col[2].z*v.z };
    }
    [[nodiscard]] constexpr Mat3 operator*(Mat3 o) const noexcept {
        return { (*this)*o.col[0], (*this)*o.col[1], (*this)*o.col[2] };
    }
    [[nodiscard]] constexpr Mat3 Transposed() const noexcept {
        return {{col[0].x,col[1].x,col[2].x},
                {col[0].y,col[1].y,col[2].y},
                {col[0].z,col[1].z,col[2].z}};
    }
    [[nodiscard]] constexpr T Determinant() const noexcept {
        return col[0].x*(col[1].y*col[2].z - col[2].y*col[1].z)
             - col[1].x*(col[0].y*col[2].z - col[2].y*col[0].z)
             + col[2].x*(col[0].y*col[1].z - col[1].y*col[0].z);
    }
    [[nodiscard]] Mat3 Inverse() const noexcept {
        T det = Determinant();
        T inv = T(1) / det;
        Mat3 r;
        r.col[0] = { (col[1].y*col[2].z-col[2].y*col[1].z)*inv,
                     (col[2].y*col[0].z-col[0].y*col[2].z)*inv,
                     (col[0].y*col[1].z-col[1].y*col[0].z)*inv };
        r.col[1] = { (col[2].x*col[1].z-col[1].x*col[2].z)*inv,
                     (col[0].x*col[2].z-col[2].x*col[0].z)*inv,
                     (col[1].x*col[0].z-col[0].x*col[1].z)*inv };
        r.col[2] = { (col[1].x*col[2].y-col[2].x*col[1].y)*inv,
                     (col[2].x*col[0].y-col[0].x*col[2].y)*inv,
                     (col[0].x*col[1].y-col[1].x*col[0].y)*inv };
        return r;
    }
};
using Mat3f = Mat3<float>;
using Mat3d = Mat3<double>;

// ============================================================
// Mat4
// ============================================================
template<Floating T>
struct Mat4 {
    Vec4<T> col[4]{};

    constexpr Mat4() noexcept
        : col{ Vec4<T>{T(1),T(0),T(0),T(0)}, Vec4<T>{T(0),T(1),T(0),T(0)},
               Vec4<T>{T(0),T(0),T(1),T(0)}, Vec4<T>{T(0),T(0),T(0),T(1)} } {}
    constexpr Mat4(Vec4<T> c0, Vec4<T> c1, Vec4<T> c2, Vec4<T> c3) noexcept : col{c0,c1,c2,c3} {}

    static constexpr Mat4 Identity() noexcept { return {}; }
    static constexpr Mat4 Zero()     noexcept {
        return {{T(0),T(0),T(0),T(0)},{T(0),T(0),T(0),T(0)},
                {T(0),T(0),T(0),T(0)},{T(0),T(0),T(0),T(0)}};
    }
    static constexpr Mat4 Translation(Vec3<T> t) noexcept {
        Mat4 m;
        m.col[3] = Vec4<T>{t.x, t.y, t.z, T(1)};
        return m;
    }
    static constexpr Mat4 Scale(Vec3<T> s) noexcept {
        Mat4 m;
        m.col[0].x = s.x; m.col[1].y = s.y; m.col[2].z = s.z;
        return m;
    }
    static Mat4 RotationX(T a) noexcept {
        T c=std::cos(a), s=std::sin(a);
        Mat4 m;
        m.col[1] = {T(0),c,s,T(0)};
        m.col[2] = {T(0),-s,c,T(0)};
        return m;
    }
    static Mat4 RotationY(T a) noexcept {
        T c=std::cos(a), s=std::sin(a);
        Mat4 m;
        m.col[0] = {c,T(0),-s,T(0)};
        m.col[2] = {s,T(0),c,T(0)};
        return m;
    }
    static Mat4 RotationZ(T a) noexcept {
        T c=std::cos(a), s=std::sin(a);
        Mat4 m;
        m.col[0] = {c,s,T(0),T(0)};
        m.col[1] = {-s,c,T(0),T(0)};
        return m;
    }
    static Mat4 RotationAxis(Vec3<T> axis, T angle) noexcept;

    // Projection matrices
    static Mat4 PerspectiveLH(T fovY, T aspect, T nearZ, T farZ) noexcept {
        T halfTan = std::tan(fovY * T(0.5));
        Mat4 m = Zero();
        m.col[0].x =  T(1) / (aspect * halfTan);
        m.col[1].y =  T(1) / halfTan;
        m.col[2].z =  (farZ + nearZ) / (farZ - nearZ);
        m.col[2].w =  T(1);
        m.col[3].z = -(T(2) * farZ * nearZ) / (farZ - nearZ);
        return m;
    }
    static Mat4 PerspectiveRH(T fovY, T aspect, T nearZ, T farZ) noexcept {
        T halfTan = std::tan(fovY * T(0.5));
        Mat4 m = Zero();
        m.col[0].x =  T(1) / (aspect * halfTan);
        m.col[1].y =  T(1) / halfTan;
        m.col[2].z = -(farZ + nearZ) / (farZ - nearZ);
        m.col[2].w = -T(1);
        m.col[3].z = -(T(2) * farZ * nearZ) / (farZ - nearZ);
        return m;
    }
    static Mat4 PerspectiveRH_ZO(T fovY, T aspect, T nearZ, T farZ) noexcept {
        T halfTan = std::tan(fovY * T(0.5));
        Mat4 m = Zero();
        m.col[0].x =  T(1) / (aspect * halfTan);
        m.col[1].y =  T(1) / halfTan;
        m.col[2].z =  farZ / (nearZ - farZ);
        m.col[2].w = -T(1);
        m.col[3].z = -(farZ * nearZ) / (farZ - nearZ);
        return m;
    }
    static Mat4 OrthoRH(T left, T right, T bottom, T top, T nearZ, T farZ) noexcept {
        Mat4 m = Zero();
        m.col[0].x =  T(2) / (right - left);
        m.col[1].y =  T(2) / (top - bottom);
        m.col[2].z = -T(2) / (farZ - nearZ);
        m.col[3].x = -(right + left)   / (right - left);
        m.col[3].y = -(top   + bottom) / (top   - bottom);
        m.col[3].z = -(farZ  + nearZ)  / (farZ  - nearZ);
        m.col[3].w =  T(1);
        return m;
    }
    static Mat4 LookAtRH(Vec3<T> eye, Vec3<T> center, Vec3<T> up) noexcept {
        Vec3<T> f = (center - eye).Normalized();
        Vec3<T> r = f.Cross(up).Normalized();
        Vec3<T> u = r.Cross(f);
        Mat4 m;
        m.col[0] = {r.x, u.x, -f.x, T(0)};
        m.col[1] = {r.y, u.y, -f.y, T(0)};
        m.col[2] = {r.z, u.z, -f.z, T(0)};
        m.col[3] = {-r.Dot(eye), -u.Dot(eye), f.Dot(eye), T(1)};
        return m;
    }
    static Mat4 LookAtLH(Vec3<T> eye, Vec3<T> center, Vec3<T> up) noexcept {
        Vec3<T> f = (center - eye).Normalized();
        Vec3<T> r = up.Cross(f).Normalized();
        Vec3<T> u = f.Cross(r);
        Mat4 m;
        m.col[0] = {r.x, u.x, f.x, T(0)};
        m.col[1] = {r.y, u.y, f.y, T(0)};
        m.col[2] = {r.z, u.z, f.z, T(0)};
        m.col[3] = {-r.Dot(eye), -u.Dot(eye), -f.Dot(eye), T(1)};
        return m;
    }

    [[nodiscard]] constexpr Vec4<T>  operator[](int i) const noexcept { return col[i]; }
    [[nodiscard]] constexpr Vec4<T>& operator[](int i)       noexcept { return col[i]; }

    [[nodiscard]] constexpr Vec4<T> operator*(Vec4<T> v) const noexcept {
        return { col[0].x*v.x + col[1].x*v.y + col[2].x*v.z + col[3].x*v.w,
                 col[0].y*v.x + col[1].y*v.y + col[2].y*v.z + col[3].y*v.w,
                 col[0].z*v.x + col[1].z*v.y + col[2].z*v.z + col[3].z*v.w,
                 col[0].w*v.x + col[1].w*v.y + col[2].w*v.z + col[3].w*v.w };
    }
    [[nodiscard]] constexpr Vec3<T> TransformPoint(Vec3<T> v) const noexcept {
        return ((*this) * Vec4<T>{v, T(1)}).xyz();
    }
    [[nodiscard]] constexpr Vec3<T> TransformDir(Vec3<T> v) const noexcept {
        return ((*this) * Vec4<T>{v, T(0)}).xyz();
    }
    [[nodiscard]] constexpr Mat4 operator*(Mat4 o) const noexcept {
        return { (*this)*o.col[0], (*this)*o.col[1], (*this)*o.col[2], (*this)*o.col[3] };
    }
    [[nodiscard]] constexpr Mat4 operator*(T s) const noexcept {
        return {col[0]*s, col[1]*s, col[2]*s, col[3]*s};
    }
    [[nodiscard]] constexpr Mat4 Transposed() const noexcept {
        Mat4 r;
        for(int c=0;c<4;++c) for(int row=0;row<4;++row) r.col[row][c] = col[c][row];
        return r;
    }
    [[nodiscard]] T Determinant() const noexcept;
    [[nodiscard]] Mat4 Inverse()  const noexcept;

    // Raw data pointer for GPU upload (column-major, standard layout)
    [[nodiscard]] const T* Data() const noexcept { return &col[0].x; }
    [[nodiscard]]       T* Data()       noexcept { return &col[0].x; }

    [[nodiscard]] constexpr Vec3<T> GetTranslation() const noexcept { return col[3].xyz(); }
    [[nodiscard]] constexpr Vec3<T> GetScale()        const noexcept {
        return { col[0].xyz().Length(), col[1].xyz().Length(), col[2].xyz().Length() };
    }
};

template<Floating T>
T Mat4<T>::Determinant() const noexcept {
    // Cofactor expansion
    T s0 = col[0].x*col[1].y - col[1].x*col[0].y;
    T s1 = col[0].x*col[1].z - col[1].x*col[0].z;
    T s2 = col[0].x*col[1].w - col[1].x*col[0].w;
    T s3 = col[0].y*col[1].z - col[1].y*col[0].z;
    T s4 = col[0].y*col[1].w - col[1].y*col[0].w;
    T s5 = col[0].z*col[1].w - col[1].z*col[0].w;
    T c5 = col[2].z*col[3].w - col[3].z*col[2].w;
    T c4 = col[2].y*col[3].w - col[3].y*col[2].w;
    T c3 = col[2].y*col[3].z - col[3].y*col[2].z;
    T c2 = col[2].x*col[3].w - col[3].x*col[2].w;
    T c1 = col[2].x*col[3].z - col[3].x*col[2].z;
    T c0 = col[2].x*col[3].y - col[3].x*col[2].y;
    return s0*c5 - s1*c4 + s2*c3 + s3*c2 - s4*c1 + s5*c0;
}

template<Floating T>
Mat4<T> Mat4<T>::Inverse() const noexcept {
    T s0 = col[0].x*col[1].y - col[1].x*col[0].y;
    T s1 = col[0].x*col[1].z - col[1].x*col[0].z;
    T s2 = col[0].x*col[1].w - col[1].x*col[0].w;
    T s3 = col[0].y*col[1].z - col[1].y*col[0].z;
    T s4 = col[0].y*col[1].w - col[1].y*col[0].w;
    T s5 = col[0].z*col[1].w - col[1].z*col[0].w;
    T c5 = col[2].z*col[3].w - col[3].z*col[2].w;
    T c4 = col[2].y*col[3].w - col[3].y*col[2].w;
    T c3 = col[2].y*col[3].z - col[3].y*col[2].z;
    T c2 = col[2].x*col[3].w - col[3].x*col[2].w;
    T c1 = col[2].x*col[3].z - col[3].x*col[2].z;
    T c0 = col[2].x*col[3].y - col[3].x*col[2].y;
    T inv = T(1) / (s0*c5 - s1*c4 + s2*c3 + s3*c2 - s4*c1 + s5*c0);
    Mat4 r;
    r.col[0] = { ( col[1].y*c5 - col[1].z*c4 + col[1].w*c3)*inv,
                 (-col[0].y*c5 + col[0].z*c4 - col[0].w*c3)*inv,
                 ( col[3].y*s5 - col[3].z*s4 + col[3].w*s3)*inv,
                 (-col[2].y*s5 + col[2].z*s4 - col[2].w*s3)*inv };
    r.col[1] = { (-col[1].x*c5 + col[1].z*c2 - col[1].w*c1)*inv,
                 ( col[0].x*c5 - col[0].z*c2 + col[0].w*c1)*inv,
                 (-col[3].x*s5 + col[3].z*s2 - col[3].w*s1)*inv,
                 ( col[2].x*s5 - col[2].z*s2 + col[2].w*s1)*inv };
    r.col[2] = { ( col[1].x*c4 - col[1].y*c2 + col[1].w*c0)*inv,
                 (-col[0].x*c4 + col[0].y*c2 - col[0].w*c0)*inv,
                 ( col[3].x*s4 - col[3].y*s2 + col[3].w*s0)*inv,
                 (-col[2].x*s4 + col[2].y*s2 - col[2].w*s0)*inv };
    r.col[3] = { (-col[1].x*c3 + col[1].y*c1 - col[1].z*c0)*inv,
                 ( col[0].x*c3 - col[0].y*c1 + col[0].z*c0)*inv,
                 (-col[3].x*s3 + col[3].y*s1 - col[3].z*s0)*inv,
                 ( col[2].x*s3 - col[2].y*s1 + col[2].z*s0)*inv };
    return r;
}

using Mat4f = Mat4<float>;
using Mat4d = Mat4<double>;

// ============================================================
// Quaternion
// ============================================================
template<Floating T>
struct Quat {
    T x{}, y{}, z{}, w{T(1)};

    constexpr Quat() noexcept = default;
    constexpr Quat(T x, T y, T z, T w) noexcept : x(x), y(y), z(z), w(w) {}

    static constexpr Quat Identity() noexcept { return {T(0), T(0), T(0), T(1)}; }
    static Quat AxisAngle(Vec3<T> axis, T angle) noexcept {
        T half = angle * T(0.5);
        T s    = std::sin(half);
        return { axis.x*s, axis.y*s, axis.z*s, std::cos(half) };
    }
    static Quat EulerXYZ(T pitch, T yaw, T roll) noexcept {
        Quat qx = AxisAngle({T(1),T(0),T(0)}, pitch);
        Quat qy = AxisAngle({T(0),T(1),T(0)}, yaw);
        Quat qz = AxisAngle({T(0),T(0),T(1)}, roll);
        return qz * qy * qx;
    }
    static Quat FromMat3(const Mat3<T>& m) noexcept {
        T trace = m[0][0] + m[1][1] + m[2][2];
        Quat q;
        if (trace > T(0)) {
            T s = T(0.5) / std::sqrt(trace + T(1));
            q.w = T(0.25) / s;
            q.x = (m[1][2] - m[2][1]) * s;
            q.y = (m[2][0] - m[0][2]) * s;
            q.z = (m[0][1] - m[1][0]) * s;
        } else if (m[0][0] > m[1][1] && m[0][0] > m[2][2]) {
            T s = T(2) * std::sqrt(T(1) + m[0][0] - m[1][1] - m[2][2]);
            q.w = (m[1][2] - m[2][1]) / s;
            q.x = T(0.25) * s;
            q.y = (m[1][0] + m[0][1]) / s;
            q.z = (m[2][0] + m[0][2]) / s;
        } else if (m[1][1] > m[2][2]) {
            T s = T(2) * std::sqrt(T(1) + m[1][1] - m[0][0] - m[2][2]);
            q.w = (m[2][0] - m[0][2]) / s;
            q.x = (m[1][0] + m[0][1]) / s;
            q.y = T(0.25) * s;
            q.z = (m[2][1] + m[1][2]) / s;
        } else {
            T s = T(2) * std::sqrt(T(1) + m[2][2] - m[0][0] - m[1][1]);
            q.w = (m[0][1] - m[1][0]) / s;
            q.x = (m[2][0] + m[0][2]) / s;
            q.y = (m[2][1] + m[1][2]) / s;
            q.z = T(0.25) * s;
        }
        return q;
    }
    static Quat LookAt(Vec3<T> forward, Vec3<T> up = Vec3<T>::Up()) noexcept {
        // Build rotation mat3 from forward direction, then convert
        Vec3<T> f = (-forward).Normalized();
        Vec3<T> r = up.Cross(f).Normalized();
        Vec3<T> u = f.Cross(r);
        return FromMat3(Mat3<T>{r, u, f});
    }

    [[nodiscard]] constexpr Quat  operator*(Quat o) const noexcept {
        return { w*o.x + x*o.w + y*o.z - z*o.y,
                 w*o.y - x*o.z + y*o.w + z*o.x,
                 w*o.z + x*o.y - y*o.x + z*o.w,
                 w*o.w - x*o.x - y*o.y - z*o.z };
    }
    [[nodiscard]] constexpr Vec3<T> operator*(Vec3<T> v) const noexcept {
        Vec3<T> qv{x, y, z};
        Vec3<T> uv  = qv.Cross(v);
        Vec3<T> uuv = qv.Cross(uv);
        return v + (uv * w + uuv) * T(2);
    }
    [[nodiscard]] constexpr Quat operator-() const noexcept { return {-x,-y,-z,-w}; }

    [[nodiscard]] constexpr T   Dot(Quat o) const noexcept { return x*o.x + y*o.y + z*o.z + w*o.w; }
    [[nodiscard]] constexpr T   LengthSq()  const noexcept { return x*x + y*y + z*z + w*w; }
    [[nodiscard]] T             Length()     const noexcept { return std::sqrt(LengthSq()); }
    [[nodiscard]] constexpr Quat Conjugate() const noexcept { return {-x,-y,-z,w}; }
    [[nodiscard]] Quat           Normalized()const noexcept { T l = Length(); return {x/l,y/l,z/l,w/l}; }
    [[nodiscard]] constexpr Quat Inverse()   const noexcept { T s=T(1)/LengthSq(); return {-x*s,-y*s,-z*s,w*s}; }

    [[nodiscard]] Vec3<T> ToEulerXYZ() const noexcept {
        Vec3<T> e;
        T sinrCosp = T(2)*(w*x + y*z);
        T cosrCosp = T(1) - T(2)*(x*x + y*y);
        e.x = std::atan2(sinrCosp, cosrCosp);
        T sinp = T(2)*(w*y - z*x);
        e.y = Abs(sinp) >= T(1) ? std::copysign(Constants::HalfPi<T>, sinp) : std::asin(sinp);
        T sinyCosp = T(2)*(w*z + x*y);
        T cosyCosp = T(1) - T(2)*(y*y + z*z);
        e.z = std::atan2(sinyCosp, cosyCosp);
        return e;
    }
    [[nodiscard]] Mat3<T> ToMat3() const noexcept {
        T xx=x*x, yy=y*y, zz=z*z;
        T xy=x*y, xz=x*z, yz=y*z;
        T wx=w*x, wy=w*y, wz=w*z;
        return {
            Vec3<T>{ T(1)-T(2)*(yy+zz),  T(2)*(xy+wz),        T(2)*(xz-wy) },
            Vec3<T>{ T(2)*(xy-wz),        T(1)-T(2)*(xx+zz),   T(2)*(yz+wx) },
            Vec3<T>{ T(2)*(xz+wy),        T(2)*(yz-wx),         T(1)-T(2)*(xx+yy) }
        };
    }
    [[nodiscard]] Mat4<T> ToMat4() const noexcept {
        Mat3<T> m3 = ToMat3();
        Mat4<T> m;
        m.col[0] = Vec4<T>{m3[0], T(0)};
        m.col[1] = Vec4<T>{m3[1], T(0)};
        m.col[2] = Vec4<T>{m3[2], T(0)};
        m.col[3] = Vec4<T>{T(0),T(0),T(0),T(1)};
        return m;
    }
    [[nodiscard]] void GetAxisAngle(Vec3<T>& axis, T& angle) const noexcept {
        Quat q = Normalized();
        angle = T(2) * std::acos(q.w);
        T s = std::sqrt(T(1) - q.w*q.w);
        if (s < Constants::Epsilon<T>) axis = {T(1),T(0),T(0)};
        else axis = { q.x/s, q.y/s, q.z/s };
    }

    [[nodiscard]] std::string ToString() const {
        return std::format("Quat({:.4f}, {:.4f}, {:.4f}, {:.4f})", x, y, z, w);
    }
};

template<Floating T>
[[nodiscard]] Quat<T> Slerp(Quat<T> a, Quat<T> b, T t) noexcept {
    T dot = a.Dot(b);
    if (dot < T(0)) { b = -b; dot = -dot; }
    if (dot > T(0.9995)) {
        return Quat<T>{ a.x + t*(b.x-a.x), a.y + t*(b.y-a.y),
                        a.z + t*(b.z-a.z), a.w + t*(b.w-a.w) }.Normalized();
    }
    T theta0 = std::acos(dot);
    T theta  = theta0 * t;
    T sinT0  = std::sin(theta0);
    T sinT   = std::sin(theta);
    T s0 = std::cos(theta) - dot * sinT / sinT0;
    T s1 = sinT / sinT0;
    return { s0*a.x + s1*b.x, s0*a.y + s1*b.y, s0*a.z + s1*b.z, s0*a.w + s1*b.w };
}

using Quatf = Quat<float>;
using Quatd = Quat<double>;

// ============================================================
// Deferred implementations that depend on Quat
// ============================================================
template<Floating T>
Mat3<T> Mat3<T>::RotationAxis(Vec3<T> axis, T angle) noexcept {
    return Quat<T>::AxisAngle(axis, angle).ToMat3();
}
template<Floating T>
Mat4<T> Mat4<T>::RotationAxis(Vec3<T> axis, T angle) noexcept {
    return Quat<T>::AxisAngle(axis, angle).ToMat4();
}

// ============================================================
// Transform (TRS)
// ============================================================
template<Floating T>
struct Transform {
    Vec3<T>  position { Vec3<T>::Zero() };
    Quat<T>  rotation { Quat<T>::Identity() };
    Vec3<T>  scale    { T(1), T(1), T(1) };

    [[nodiscard]] Mat4<T> ToMat4() const noexcept {
        return Mat4<T>::Translation(position)
             * rotation.ToMat4()
             * Mat4<T>::Scale(scale);
    }
    [[nodiscard]] Transform Inverse() const noexcept {
        Transform inv;
        inv.scale    = { T(1)/scale.x, T(1)/scale.y, T(1)/scale.z };
        inv.rotation = rotation.Inverse();
        inv.position = inv.rotation * (inv.scale * (-position));
        return inv;
    }
    [[nodiscard]] Vec3<T> TransformPoint(Vec3<T> p) const noexcept {
        return position + rotation * (scale * p);
    }
    [[nodiscard]] Vec3<T> TransformDir(Vec3<T> d) const noexcept {
        return rotation * (scale * d);
    }
    static Transform Lerp(Transform a, Transform b, T t) noexcept {
        return { Math::Lerp(a.position, b.position, t),
                 Slerp(a.rotation, b.rotation, t),
                 Math::Lerp(a.scale, b.scale, t) };
    }
};

using Transformf = Transform<float>;
using Transformd = Transform<double>;

// ============================================================
// Color (RGBA float)
// ============================================================
struct Color {
    float r{1.f}, g{1.f}, b{1.f}, a{1.f};

    constexpr Color() noexcept = default;
    constexpr Color(float r, float g, float b, float a = 1.f) noexcept : r(r), g(g), b(b), a(a) {}
    explicit constexpr Color(uint32_t rgba) noexcept
        : r(((rgba>>24)&0xFF)/255.f), g(((rgba>>16)&0xFF)/255.f),
          b(((rgba>>8) &0xFF)/255.f), a(( rgba      &0xFF)/255.f) {}

    static constexpr Color White()       noexcept { return {1,1,1,1}; }
    static constexpr Color Black()       noexcept { return {0,0,0,1}; }
    static constexpr Color Red()         noexcept { return {1,0,0,1}; }
    static constexpr Color Green()       noexcept { return {0,1,0,1}; }
    static constexpr Color Blue()        noexcept { return {0,0,1,1}; }
    static constexpr Color Yellow()      noexcept { return {1,1,0,1}; }
    static constexpr Color Cyan()        noexcept { return {0,1,1,1}; }
    static constexpr Color Magenta()     noexcept { return {1,0,1,1}; }
    static constexpr Color Transparent() noexcept { return {0,0,0,0}; }

    [[nodiscard]] constexpr Color operator*(float s) const noexcept { return {r*s, g*s, b*s, a*s}; }
    [[nodiscard]] constexpr Color operator+(Color o) const noexcept { return {r+o.r, g+o.g, b+o.b, a+o.a}; }
    [[nodiscard]] constexpr Color operator*(Color o) const noexcept { return {r*o.r, g*o.g, b*o.b, a*o.a}; }

    [[nodiscard]] uint32_t ToRGBA8() const noexcept {
        auto clamp = [](float v){ return (uint32_t)(Clamp(v, 0.f, 1.f)*255.f + 0.5f); };
        return (clamp(r)<<24)|(clamp(g)<<16)|(clamp(b)<<8)|clamp(a);
    }
    [[nodiscard]] Vec4<float> ToVec4() const noexcept { return {r, g, b, a}; }

    // Linear <-> sRGB
    [[nodiscard]] inline Color ToLinear()  const noexcept;
    [[nodiscard]] inline Color ToSRGB()    const noexcept;

    static Color Lerp(Color a, Color b, float t) noexcept {
        return { Math::Lerp(a.r,b.r,t), Math::Lerp(a.g,b.g,t),
                 Math::Lerp(a.b,b.b,t), Math::Lerp(a.a,b.a,t) };
    }
    // HSV <-> RGB
    inline static Color FromHSV(float h, float s, float v, float a = 1.f) noexcept;
    inline void         ToHSV(float& h, float& s, float& v) const noexcept;
};

inline float GammaToLinear(float c) noexcept {
    return c <= 0.04045f ? c / 12.92f : std::pow((c + 0.055f) / 1.055f, 2.4f);
}
inline float LinearToGamma(float c) noexcept {
    return c <= 0.0031308f ? c * 12.92f : 1.055f * std::pow(c, 1.f/2.4f) - 0.055f;
}
Color Color::ToLinear() const noexcept {
    return { GammaToLinear(r), GammaToLinear(g), GammaToLinear(b), a };
}
Color Color::ToSRGB() const noexcept {
    return { LinearToGamma(r), LinearToGamma(g), LinearToGamma(b), a };
}
Color Color::FromHSV(float h, float s, float v, float a) noexcept {
    if (s == 0.f) return {v,v,v,a};
    h = Mod(h, 360.f) / 60.f;
    int   i = (int)h;
    float f = h - (float)i;
    float p = v*(1.f-s), q = v*(1.f-s*f), t = v*(1.f-s*(1.f-f));
    switch(i) {
        case 0: return {v,t,p,a}; case 1: return {q,v,p,a};
        case 2: return {p,v,t,a}; case 3: return {p,q,v,a};
        case 4: return {t,p,v,a}; default: return {v,p,q,a};
    }
}
void Color::ToHSV(float& h, float& s, float& v) const noexcept {
    float cmax=Max(r,Max(g,b)), cmin=Min(r,Min(g,b)), d=cmax-cmin;
    v = cmax;
    s = cmax < 1e-6f ? 0.f : d/cmax;
    if (d < 1e-6f) { h=0.f; return; }
    if (cmax==r) h=60.f*Mod((g-b)/d,6.f);
    else if(cmax==g) h=60.f*((b-r)/d+2.f);
    else             h=60.f*((r-g)/d+4.f);
}

// ============================================================
// Plane
// ============================================================
template<Floating T>
struct Plane {
    Vec3<T> normal{};
    T       d{};

    constexpr Plane() noexcept = default;
    Plane(Vec3<T> n, T d) noexcept : normal(n.Normalized()), d(d) {}
    Plane(Vec3<T> n, Vec3<T> point) noexcept : normal(n.Normalized()), d(-n.Normalized().Dot(point)) {}
    static Plane FromThreePoints(Vec3<T> a, Vec3<T> b, Vec3<T> c) noexcept {
        return Plane{ (b-a).Cross(c-a), a };
    }
    [[nodiscard]] T SignedDist(Vec3<T> p)  const noexcept { return normal.Dot(p) + d; }
    [[nodiscard]] T Distance(Vec3<T> p)    const noexcept { return Abs(SignedDist(p)); }
    [[nodiscard]] Vec3<T> Project(Vec3<T> p) const noexcept { return p - normal * SignedDist(p); }
    [[nodiscard]] Vec3<T> Reflect(Vec3<T> p) const noexcept { return p - normal * (T(2)*SignedDist(p)); }
};
using Planef = Plane<float>;

// ============================================================
// Ray
// ============================================================
template<Floating T>
struct Ray {
    Vec3<T> origin{};
    Vec3<T> direction{};

    Ray() noexcept = default;
    Ray(Vec3<T> o, Vec3<T> d) noexcept : origin(o), direction(d.Normalized()) {}

    [[nodiscard]] Vec3<T> At(T t) const noexcept { return origin + direction * t; }

    // Returns t >= 0 if intersection, else -1
    [[nodiscard]] T IntersectPlane(Plane<T> p) const noexcept {
        T denom = p.normal.Dot(direction);
        if (Abs(denom) < Constants::Epsilon<T>) return T(-1);
        return -(p.normal.Dot(origin) + p.d) / denom;
    }
    [[nodiscard]] T IntersectSphere(Vec3<T> center, T radius) const noexcept {
        Vec3<T> oc = origin - center;
        T a = direction.Dot(direction);
        T b = T(2) * oc.Dot(direction);
        T c = oc.Dot(oc) - radius*radius;
        T disc = b*b - T(4)*a*c;
        if (disc < T(0)) return T(-1);
        return (-b - std::sqrt(disc)) / (T(2)*a);
    }
};
using Rayf = Ray<float>;

// ============================================================
// AABB
// ============================================================
template<Floating T>
struct AABB {
    Vec3<T> min{ Constants::Infinity<T>, Constants::Infinity<T>,  Constants::Infinity<T>};
    Vec3<T> max{-Constants::Infinity<T>,-Constants::Infinity<T>, -Constants::Infinity<T>};

    constexpr AABB() noexcept = default;
    constexpr AABB(Vec3<T> min, Vec3<T> max) noexcept : min(min), max(max) {}
    static AABB FromCenterExtents(Vec3<T> c, Vec3<T> e) noexcept { return {c-e, c+e}; }

    [[nodiscard]] constexpr Vec3<T> Center()  const noexcept { return (min+max) * T(0.5); }
    [[nodiscard]] constexpr Vec3<T> Extents() const noexcept { return (max-min) * T(0.5); }
    [[nodiscard]] constexpr Vec3<T> Size()    const noexcept { return max - min; }
    [[nodiscard]] constexpr bool    IsValid() const noexcept { return min.x<=max.x && min.y<=max.y && min.z<=max.z; }

    constexpr void Expand(Vec3<T> p) noexcept { min = min.Min(p); max = max.Max(p); }
    constexpr void Expand(AABB o)    noexcept { min = min.Min(o.min); max = max.Max(o.max); }

    [[nodiscard]] constexpr bool Contains(Vec3<T> p) const noexcept {
        return p.x>=min.x && p.x<=max.x && p.y>=min.y && p.y<=max.y && p.z>=min.z && p.z<=max.z;
    }
    [[nodiscard]] constexpr bool Intersects(AABB o) const noexcept {
        return min.x<=o.max.x && max.x>=o.min.x && min.y<=o.max.y &&
               max.y>=o.min.y && min.z<=o.max.z && max.z>=o.min.z;
    }
    [[nodiscard]] T IntersectRay(Ray<T> r, T& tMax) const noexcept {
        T tMin = T(0);
        tMax   = Constants::Infinity<T>;
        for (int i=0;i<3;++i) {
            T invD = T(1) / r.direction[i];
            T t0   = (min[i] - r.origin[i]) * invD;
            T t1   = (max[i] - r.origin[i]) * invD;
            if (invD < T(0)) std::swap(t0, t1);
            tMin = Max(tMin, t0);
            tMax = Min(tMax, t1);
            if (tMax < tMin) return T(-1);
        }
        return tMin;
    }
    [[nodiscard]] AABB Transformed(Mat4<T> m) const noexcept {
        // Transform 8 corners
        Vec3<T> corners[8] = {
            {min.x,min.y,min.z},{max.x,min.y,min.z},{min.x,max.y,min.z},{max.x,max.y,min.z},
            {min.x,min.y,max.z},{max.x,min.y,max.z},{min.x,max.y,max.z},{max.x,max.y,max.z}
        };
        AABB result;
        for (auto& c : corners) result.Expand(m.TransformPoint(c));
        return result;
    }
};
using AABBf = AABB<float>;

// ============================================================
// Sphere
// ============================================================
template<Floating T>
struct Sphere {
    Vec3<T> center{};
    T       radius{};

    constexpr Sphere() noexcept = default;
    constexpr Sphere(Vec3<T> c, T r) noexcept : center(c), radius(r) {}

    [[nodiscard]] constexpr bool Contains(Vec3<T> p) const noexcept {
        return (p - center).LengthSq() <= radius*radius;
    }
    [[nodiscard]] constexpr bool Intersects(Sphere o) const noexcept {
        T dist2 = (center - o.center).LengthSq();
        T sum   = radius + o.radius;
        return dist2 <= sum*sum;
    }
    [[nodiscard]] constexpr bool Intersects(AABB<T> box) const noexcept {
        Vec3<T> closest = center.Max(box.min).Min(box.max);
        return (closest - center).LengthSq() <= radius*radius;
    }
};
using Spheref = Sphere<float>;

// ============================================================
// Frustum (6 planes, extracted from a VP matrix)
// ============================================================
template<Floating T>
struct Frustum {
    Plane<T> planes[6]; // Left, Right, Bottom, Top, Near, Far

    static Frustum FromMatrix(Mat4<T> m) noexcept {
        // Gribb/Hartmann method
        Frustum f;
        auto extract = [&](int i, T a, T b, T c, T d) {
            Vec3<T> n = { a, b, c };
            T len = n.Length();
            f.planes[i] = Plane<T>{ n/len, d/len };
        };
        // Left
        extract(0, m[0].w+m[0].x, m[1].w+m[1].x, m[2].w+m[2].x, m[3].w+m[3].x);
        // Right
        extract(1, m[0].w-m[0].x, m[1].w-m[1].x, m[2].w-m[2].x, m[3].w-m[3].x);
        // Bottom
        extract(2, m[0].w+m[0].y, m[1].w+m[1].y, m[2].w+m[2].y, m[3].w+m[3].y);
        // Top
        extract(3, m[0].w-m[0].y, m[1].w-m[1].y, m[2].w-m[2].y, m[3].w-m[3].y);
        // Near
        extract(4, m[0].w+m[0].z, m[1].w+m[1].z, m[2].w+m[2].z, m[3].w+m[3].z);
        // Far
        extract(5, m[0].w-m[0].z, m[1].w-m[1].z, m[2].w-m[2].z, m[3].w-m[3].z);
        return f;
    }
    [[nodiscard]] bool ContainsPoint(Vec3<T> p) const noexcept {
        for (auto& pl : planes) if (pl.SignedDist(p) < T(0)) return false;
        return true;
    }
    [[nodiscard]] bool IntersectsSphere(Sphere<T> s) const noexcept {
        for (auto& pl : planes) if (pl.SignedDist(s.center) < -s.radius) return false;
        return true;
    }
    [[nodiscard]] bool IntersectsAABB(AABB<T> box) const noexcept {
        Vec3<T> c = box.Center(), e = box.Extents();
        for (auto& pl : planes) {
            T r = e.x*Abs(pl.normal.x) + e.y*Abs(pl.normal.y) + e.z*Abs(pl.normal.z);
            if (pl.SignedDist(c) < -r) return false;
        }
        return true;
    }
};
using Frustumf = Frustum<float>;

// ============================================================
// Interpolation Curves
// ============================================================
// Bezier
template<Floating T>
[[nodiscard]] Vec3<T> BezierCubic(Vec3<T> p0, Vec3<T> p1, Vec3<T> p2, Vec3<T> p3, T t) noexcept {
    T u = T(1)-t;
    return p0*(u*u*u) + p1*(T(3)*u*u*t) + p2*(T(3)*u*t*t) + p3*(t*t*t);
}
template<Floating T>
[[nodiscard]] Vec3<T> BezierCubicDeriv(Vec3<T> p0, Vec3<T> p1, Vec3<T> p2, Vec3<T> p3, T t) noexcept {
    T u = T(1)-t;
    return (p1-p0)*(T(3)*u*u) + (p2-p1)*(T(6)*u*t) + (p3-p2)*(T(3)*t*t);
}
// Hermite
template<Floating T>
[[nodiscard]] Vec3<T> HermiteCubic(Vec3<T> p0, Vec3<T> m0, Vec3<T> p1, Vec3<T> m1, T t) noexcept {
    T t2=t*t, t3=t2*t;
    T h00 = T(2)*t3 - T(3)*t2 + T(1);
    T h10 = t3 - T(2)*t2 + t;
    T h01 = T(-2)*t3 + T(3)*t2;
    T h11 = t3 - t2;
    return p0*h00 + m0*h10 + p1*h01 + m1*h11;
}
// Catmull-Rom
template<Floating T>
[[nodiscard]] Vec3<T> CatmullRom(Vec3<T> p0, Vec3<T> p1, Vec3<T> p2, Vec3<T> p3, T t) noexcept {
    return HermiteCubic(p1, (p2-p0)*T(0.5), p2, (p3-p1)*T(0.5), t);
}

// ============================================================
// PCG32 Random Number Generator
// ============================================================
struct PCG32 {
    uint64_t state{0x853c49e6748fea9bULL};
    uint64_t inc   {0xda3e39cb94b95bdbULL};

    explicit PCG32(uint64_t seed = 42, uint64_t seq = 1) noexcept {
        state = 0;
        inc = (seq << 1u) | 1u;
        Next();
        state += seed;
        Next();
    }

    [[nodiscard]] uint32_t Next() noexcept {
        uint64_t old = state;
        state = old * 6364136223846793005ULL + inc;
        uint32_t xorshifted = (uint32_t)(((old >> 18u) ^ old) >> 27u);
        uint32_t rot = (uint32_t)(old >> 59u);
        return (xorshifted >> rot) | (xorshifted << ((-rot) & 31u));
    }
    // [0, 1)
    [[nodiscard]] float  NextFloat()  noexcept { return (float) (Next() >> 8) * (1.f / (1<<24)); }
    [[nodiscard]] double NextDouble() noexcept { return (double)(Next() >> 11) * (1.0 / (1ULL<<53)); }
    // [lo, hi)
    [[nodiscard]] float  RangeF(float lo, float hi) noexcept { return lo + NextFloat()*(hi-lo); }
    // [lo, hi]
    [[nodiscard]] int32_t RangeI(int32_t lo, int32_t hi) noexcept {
        return lo + (int32_t)(Next() % (uint32_t)(hi - lo + 1));
    }
    [[nodiscard]] Vec2<float> UnitDisk() noexcept {
        while (true) {
            float x = RangeF(-1.f,1.f), y = RangeF(-1.f,1.f);
            if (x*x+y*y < 1.f) return {x, y};
        }
    }
    [[nodiscard]] Vec3<float> UnitSphere() noexcept {
        while (true) {
            float x=RangeF(-1,1), y=RangeF(-1,1), z=RangeF(-1,1);
            if (x*x+y*y+z*z < 1.f) return Vec3<float>{x,y,z}.Normalized();
        }
    }
};

// ============================================================
// Hash / Noise helpers
// ============================================================
namespace detail {
    inline uint32_t Hash(uint32_t x) noexcept {
        x = ((x >> 16) ^ x) * 0x45d9f3bU;
        x = ((x >> 16) ^ x) * 0x45d9f3bU;
        return (x >> 16) ^ x;
    }
    inline uint32_t Hash(uint32_t x, uint32_t y)           noexcept { return Hash(x ^ (Hash(y) << 16)); }
    inline uint32_t Hash(uint32_t x, uint32_t y, uint32_t z) noexcept { return Hash(x ^ (Hash(y,z) << 8)); }

    inline float  GradientF(uint32_t h, float  x, float  y, float  z) noexcept {
        int hh = (int)(h & 15);
        float u = hh<8 ? x : y;
        float v = hh<4 ? y : (hh==12||hh==14 ? x : z);
        return ((hh&1) ? -u : u) + ((hh&2) ? -v : v);
    }
    inline float  Fade(float  t) noexcept { return t*t*t*(t*(t*6.f-15.f)+10.f); }
}

// Value noise 2D [−1, 1]
[[nodiscard]] inline float ValueNoise2D(float x, float y) noexcept {
    int ix = (int)std::floor(x), iy = (int)std::floor(y);
    float fx = x-ix, fy = y-iy;
    float u = detail::Fade(fx), v = detail::Fade(fy);
    auto r = [](int a, int b){ return (float)detail::Hash((uint32_t)a,(uint32_t)b) / (float)UINT32_MAX * 2.f - 1.f; };
    return Lerp(Lerp(r(ix,iy), r(ix+1,iy), u), Lerp(r(ix,iy+1), r(ix+1,iy+1), u), v);
}

// Value noise 3D
[[nodiscard]] inline float ValueNoise3D(float x, float y, float z) noexcept {
    int ix=(int)std::floor(x), iy=(int)std::floor(y), iz=(int)std::floor(z);
    float fx=x-ix, fy=y-iy, fz=z-iz;
    float u=detail::Fade(fx), v=detail::Fade(fy), w=detail::Fade(fz);
    auto r=[](int a,int b,int c){ return (float)detail::Hash((uint32_t)a,(uint32_t)b,(uint32_t)c)/(float)UINT32_MAX*2.f-1.f; };
    return Lerp(Lerp(Lerp(r(ix,iy,iz),r(ix+1,iy,iz),u),Lerp(r(ix,iy+1,iz),r(ix+1,iy+1,iz),u),v),
                Lerp(Lerp(r(ix,iy,iz+1),r(ix+1,iy,iz+1),u),Lerp(r(ix,iy+1,iz+1),r(ix+1,iy+1,iz+1),u),v),w);
}

// Fractal Brownian Motion
[[nodiscard]] inline float FBM2D(float x, float y, int octaves=6, float lacunarity=2.f, float gain=0.5f) noexcept {
    float value=0, amp=0.5f, freq=1.f;
    for(int i=0;i<octaves;++i){ value+=amp*ValueNoise2D(x*freq,y*freq); freq*=lacunarity; amp*=gain; }
    return value;
}
[[nodiscard]] inline float FBM3D(float x, float y, float z, int octaves=6, float lacunarity=2.f, float gain=0.5f) noexcept {
    float value=0, amp=0.5f, freq=1.f;
    for(int i=0;i<octaves;++i){ value+=amp*ValueNoise3D(x*freq,y*freq,z*freq); freq*=lacunarity; amp*=gain; }
    return value;
}

// ============================================================
// Easing functions
// ============================================================
namespace Ease {
    template<Floating T> [[nodiscard]] T InSine(T t)    noexcept { return T(1)-std::cos(t*Constants::HalfPi<T>); }
    template<Floating T> [[nodiscard]] T OutSine(T t)   noexcept { return std::sin(t*Constants::HalfPi<T>); }
    template<Floating T> [[nodiscard]] T InOutSine(T t) noexcept { return -(std::cos(Constants::Pi<T>*t)-T(1))*T(0.5); }
    template<Floating T> [[nodiscard]] T InQuad(T t)    noexcept { return t*t; }
    template<Floating T> [[nodiscard]] T OutQuad(T t)   noexcept { return T(1)-(T(1)-t)*(T(1)-t); }
    template<Floating T> [[nodiscard]] T InOutQuad(T t) noexcept { return t<T(0.5) ? T(2)*t*t : T(1)-Pow2(T(-2)*t+T(2))*T(0.5); }
    template<Floating T> [[nodiscard]] T InCubic(T t)   noexcept { return t*t*t; }
    template<Floating T> [[nodiscard]] T OutCubic(T t)  noexcept { return T(1)-Pow3(T(1)-t); }
    template<Floating T> [[nodiscard]] T InOutCubic(T t)noexcept { return t<T(0.5) ? T(4)*t*t*t : T(1)-Pow3(T(-2)*t+T(2))*T(0.5); }
    template<Floating T> [[nodiscard]] T InExpo(T t)    noexcept { return t==T(0) ? T(0) : std::pow(T(2),T(10)*t-T(10)); }
    template<Floating T> [[nodiscard]] T OutExpo(T t)   noexcept { return t==T(1) ? T(1) : T(1)-std::pow(T(2),T(-10)*t); }
    template<Floating T> [[nodiscard]] T InBack(T t, T s=T(1.70158)) noexcept { return t*t*((s+T(1))*t-s); }
    template<Floating T> [[nodiscard]] T OutBack(T t, T s=T(1.70158)) noexcept {
        T u=t-T(1); return u*u*((s+T(1))*u+s)+T(1);
    }
    template<Floating T> [[nodiscard]] T OutBounce(T t) noexcept {
        if (t < T(1)/T(2.75)) return T(7.5625)*t*t;
        if (t < T(2)/T(2.75)) { t-=T(1.5)/T(2.75);   return T(7.5625)*t*t + T(0.75); }
        if (t < T(2.5)/T(2.75)){ t-=T(2.25)/T(2.75); return T(7.5625)*t*t + T(0.9375); }
        t-=T(2.625)/T(2.75);  return T(7.5625)*t*t + T(0.984375);
    }
    template<Floating T> [[nodiscard]] T InBounce(T t) noexcept { return T(1)-OutBounce(T(1)-t); }
    template<Floating T> [[nodiscard]] T InElastic(T t) noexcept {
        if (t==T(0)||t==T(1)) return t;
        return -std::pow(T(2), T(10)*t-T(10)) * std::sin((t*T(10)-T(10.75))*Constants::TwoPi<T>/T(3));
    }
    template<Floating T> [[nodiscard]] T OutElastic(T t) noexcept {
        if (t==T(0)||t==T(1)) return t;
        return std::pow(T(2),T(-10)*t)*std::sin((t*T(10)-T(0.75))*Constants::TwoPi<T>/T(3))+T(1);
    }
}

// ============================================================
// Rect (2D)
// ============================================================
template<Floating T>
struct Rect {
    T x{}, y{}, width{}, height{};

    constexpr Rect() noexcept = default;
    constexpr Rect(T x, T y, T w, T h) noexcept : x(x), y(y), width(w), height(h) {}
    static Rect FromMinMax(Vec2<T> mn, Vec2<T> mx) noexcept { return {mn.x, mn.y, mx.x-mn.x, mx.y-mn.y}; }

    [[nodiscard]] constexpr T MinX() const noexcept { return x; }
    [[nodiscard]] constexpr T MaxX() const noexcept { return x+width; }
    [[nodiscard]] constexpr T MinY() const noexcept { return y; }
    [[nodiscard]] constexpr T MaxY() const noexcept { return y+height; }
    [[nodiscard]] constexpr Vec2<T> Center() const noexcept { return {x+width*T(0.5), y+height*T(0.5)}; }
    [[nodiscard]] constexpr bool Contains(Vec2<T> p) const noexcept {
        return p.x>=x && p.x<=x+width && p.y>=y && p.y<=y+height;
    }
    [[nodiscard]] constexpr bool Intersects(Rect o) const noexcept {
        return x<o.x+o.width && x+width>o.x && y<o.y+o.height && y+height>o.y;
    }
    [[nodiscard]] Rect Inflated(T amount) const noexcept {
        return {x-amount, y-amount, width+T(2)*amount, height+T(2)*amount};
    }
};
using Rectf = Rect<float>;
using Recti = Rect<float>; // convenience

// ============================================================
// Utility: Barycentric coordinates
// ============================================================
template<Floating T>
[[nodiscard]] Vec3<T> BarycentricCoords(Vec3<T> p, Vec3<T> a, Vec3<T> b, Vec3<T> c) noexcept {
    Vec3<T> v0=b-a, v1=c-a, v2=p-a;
    T d00=v0.Dot(v0), d01=v0.Dot(v1), d11=v1.Dot(v1);
    T d20=v2.Dot(v0), d21=v2.Dot(v1);
    T inv = T(1) / (d00*d11 - d01*d01);
    T v   = (d11*d20 - d01*d21)*inv;
    T w   = (d00*d21 - d01*d20)*inv;
    return {T(1)-v-w, v, w};
}

// ============================================================
// Common typedefs & shortcuts
// ============================================================
using float2  = Vec2<float>;
using float3  = Vec3<float>;
using float4  = Vec4<float>;
using float2x2= Mat2<float>;
using float3x3= Mat3<float>;
using float4x4= Mat4<float>;

} // namespace Nucleus::Math