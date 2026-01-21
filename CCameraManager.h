#pragma once
#include "CFPSCamera.h"













namespace S4League
{
	class CCameraManager
	{
	public:
		char pad_01[0x0C];
		CFPSCamera* m_CFPSCamera;
		int* m_CObserverCamera;
		int* m_CFocusCamera;
		int* m_CTargetCamera;
		int* m_CMovieCamera;
		int* m_CFreeCamera;
		int* m_CSpectateCamera;
		int* m_CArena;

		int* m_CurrentCamera;
	};
}