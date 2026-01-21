#pragma once
#include <math.h>













class vec4
{
public:
	float x, y, z, w;
};

class vec2
{
public:
	float x, y;
	vec2() {}
	vec2(float _x, float _y) { x = _x; y = _y; }
};

class vec3
{
public:
	float x, y, z;

	vec3() {}
	vec3(float x1, float zy1, float z1) { x = x1; y = zy1; z = z1; }
	vec3(vec4 vec)
	{
		x = vec.x;
		y = vec.y;
		z = vec.z;
	}
	void Normalize_01()
	{
		if (this->y > 360)
			this->y = fmod(this->y, 360.f);

		if (this->y < -360)
			this->y = fmod(this->y, -360.f);
	}
	void Smooth(float smoothness)
	{
		x /= smoothness;
		y /= smoothness;
	}
	void ClampAngles() {
		if (this->x > 89.0f && this->x <= 180.0f)
			this->x = 89.0f;
		if (this->x > 180.0f)
			this->x = this->x - 360.0f;
		if (this->x < -89.0f)
			this->x = -89.0f;
		if (this->y > 180.0f)
			this->y = this->y - 360.0f;
		if (this->y < -180.0f)
			this->y = this->y + 360.0f;
	}

	void Normalize_02() {
		if (this->x > 180)
			this->x -= 360.0f;
		if (this->x < 180)
			this->x += 360.0f;
		if (this->y > 180)
			this->y -= 360.0f;
		if (this->y < 180)
			this->y += 360.0f;
	}
	vec3 operator-(const vec3& lhs) {
		return vec3(x - lhs.x, y - lhs.y, z - lhs.z);
	}
};

