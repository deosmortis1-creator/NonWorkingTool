#pragma once
#include "globals.h"
















namespace S4League
{
	class CWeaponSystem
	{
	public:
		CWeaponSystem();
		virtual ~CWeaponSystem();
		class CActor* baseActor;
		void* CWeapon1;
		void* CWeapon2;
		void* CWeapon3;

		void* CClientItem1;
		void* CClientItem2;
		void* CClientItem3;
		int Unk1;

		int slot;
		int slot2;


	};
}