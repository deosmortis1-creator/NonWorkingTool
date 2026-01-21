#pragma once
#include "CActor.h"
#include "CCameraManager.h"














namespace S4League
{
	class CGameManager
	{
	public:
		char pad_0[0x1C];
		void* m_TeamManager;
		char pad_1[0x18];
		CCameraManager* m_CCameraManager;
		char pad_2[0xD4];
		CActor* LocalActor;
		char pad_3[0x18];
		void* m_CGameRoomManager;
		char pad_4[0x20];
		int crosshairID = 0;

	};
}