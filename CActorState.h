#pragma once
#include "CCameraManager.h"
#include "S4Constants.h"














namespace S4League
{
	class CActorState
	{
	public:
		virtual ~CActorState();
		std::int32_t Unk1;
		class CActor* ActorInstance;
		std::int32_t Unk2;
		std::int32_t WeaponID;
		std::int32_t Unk4;
		std::int32_t Unk5;
		ClientActorState State;
	};

}