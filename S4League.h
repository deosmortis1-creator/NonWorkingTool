#pragma once
#include "CGameManager.h"
#include "globals.h"



















namespace S4League
{
	typedef void(__fastcall* tChangeSlot)(void* weaponsystem, DWORD edx, int slot);
	typedef void(__fastcall* tSetState)(CActor* actor, DWORD edx, CActorState* state);
	extern tChangeSlot pChangeSlot;
	extern tSetState pSetState;
	extern std::int32_t s4base;
	extern CGameManager* GameManager;
	void Initialize();
}