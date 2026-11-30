#pragma once
template<typename T>
concept Number = std::is_arithmetic_v<T>;

constexpr float PI = std::numbers::pi_v<float>;
constexpr float DegToRad(float deg) { return deg * (PI / 180.f); }
constexpr float RadToDeg(float rad) { return rad * (180.f / PI); }
struct Vector2
{
	Vector2() = default;
	template<Number X, Number Y>
	Vector2(X x, Y y)
		: x((float)x)
		, y((float)y)
	{}
	Vector2 operator +(const Vector2& other) const { return Vector2(x + other.x, y + other.y); }
	Vector2 operator -(const Vector2& other) const { return Vector2(x - other.x, y - other.y); }
	//Vec2 operator *(const Vec2& other) const { return Vec2(x * other.x, y * other.y); }
	Vector2 operator*(const Vector2&) const = delete;
	Vector2 operator/(const Vector2&) const = delete;
	Vector2 operator *(float val) const { return Vector2(x * val, y * val); }
	// ³ª´°¼À Ãß°¡
	Vector2 operator/(float val) const
	{
		return (std::fabs(val) > FLT_EPSILON) ? Vector2(x / val, y / val) : Vector2{};
	}
	Vector2 operator-() const { return Vector2(-x, -y); }

	Vector2& operator +=(const Vector2& other) { x += other.x; y += other.y; return *this; }
	Vector2& operator -=(const Vector2& other) { x -= other.x; y -= other.y; return *this; }
	Vector2& operator *=(const Vector2& other) { x *= other.x; y *= other.y; return *this; }
	Vector2& operator*=(float val) { x *= val; y *= val; return *this; }
	// ³ª´°¼À Ãß°¡
	Vector2& operator/=(float val)
	{
		*this = *this / val;
		return *this;
	}
	float LengthSquared() const { return x * x + y * y; }
	float Length() const { return std::sqrt(LengthSquared()); }
	Vector2 Normalized() const
	{
		float len = Length();
		return (len > FLT_EPSILON) ? Vector2(x / len, y / len) : Vector2{};
	}
	float Angle() const { return std::atan2(y, x); }
	static Vector2 FromAngle(float rad) { return Vector2{ std::cos(rad), std::sin(rad) }; }
	static float Distance(const Vector2& a, const Vector2& b) { return (a - b).Length(); }
	float Dot(const Vector2& other) const { return x * other.x + y * other.y; }
	float Cross(const Vector2& other) const { return x * other.y - y * other.x; }
	Vector2 Rotated(float rad) const
	{
		float cos = std::cos(rad), sin = std::sin(rad);
		return Vector2{ x * cos - y * sin, x * sin + y * cos };
	}

	float x = 0.f;
	float y = 0.f;
};
