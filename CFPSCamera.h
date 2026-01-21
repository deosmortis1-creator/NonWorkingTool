#pragma once
#include "math_structs.h"

















namespace S4League
{
	class CFPSCamera
	{
	public:
		virtual ~CFPSCamera();
		char pad_00[0x08];
		vec3 camera_pos;
		char pad_01[0x134];
		vec3 ViewAngles;
		vec2 GetView()
		{
			return vec2(ViewAngles.x, fmod(ViewAngles.y + 180 * 361, 360) - 180);
		}
	};
}