#pragma once
#include <cstdint>
#include <iostream>
#include "CActorMesh.h"
#include "CActorStateContainer.h"
#include "CWeaponSystem.h"
#include "s_ptr.h"












namespace S4League
{
	class CActor : s_ptr
	{
	public:
		CActor();
		virtual ~CActor();
		virtual bool function8(int32_t unk_classptr, int32_t a3) = 0;								// 8
		virtual void function9(int32_t unk_classptr) = 0;											// 9
		virtual void function10(int32_t a1) = 0;													// 10
		virtual void get_player_id(int32_t* a2) = 0;												// 11 || Sets *a2 to m_playerID - Returns a2
		virtual void reset_player_id(int32_t* a1) = 0;												// 12 || Sets *a1 to zero - Returns a1
		virtual int get_player_name(int32_t* a2) = 0;												// 13 || Returns m_playerName in a1
		virtual void* get_team() = 0;																// 14 || Returns m_playerTeam
		virtual bool is_focus() = 0;																// 15 || Returns m_isFocus
		virtual int8_t function16() = 0;															// 16 || Returns 0
		virtual bool function17() = 0;																// 17 ||
		virtual int8_t function18() = 0;															// 18 || Returns CActor + 440
		virtual bool is_immortal() = 0;																// 19 || If CActor + 812 <= CActor 816 -> Returns true - Rlse returns false
		virtual int32_t function20(uint32_t a2) = 0;												// 20 || 
		virtual int32_t get_immotal_time() = 0;														// 21 || If CActor + 812 <= CActor 816 -> Returns CActor + 812 - CActor 816
		virtual int32_t function22(int32_t a2) = 0;													// 22
		virtual int32_t function23(float a2) = 0;													// 23 || 
		virtual float function24() = 0;																// 24 || Returns something inside m_iActorStats
		virtual float function25() = 0;																// 25 || Returns something inside m_iActorStats
		virtual float function26() = 0;																// 26
		virtual float function27() = 0;																// 27
		virtual int32_t function28(float a2, float a3, float a4) = 0;								// 28
		virtual int32_t function29(float a2, float a3, float a4) = 0;								// 29
		virtual int32_t set_actor_coordinates(float newCoords) = 0;									// 30 || Sets coordinates to CActor + 136
		virtual int32_t get_actor_coordinates(float* currentCoords) = 0;					// 31 || Gets coordinates from CActor + 136
		virtual int32_t get_actor_coordinates2(float* currentCoords) = 0;							// 32 || Gets coordinates from CActor + 136
		virtual int32_t function33(int32_t* a2) = 0;												// 33 || Returns a2 + 12
		virtual int32_t function34(float newCoords) = 0;											// 34 || Sets coordinates to CActor + 188
		virtual int32_t function35(float* currentCoords) = 0;										// 35 || Gets coordinates from CActor + 188
		virtual int32_t function36(float* currentCoords) = 0;										// 36 || Gets coordinates from CActor + 224
		virtual float get_hp() = 0;																	// 37 ||
		virtual bool set_max_hp(float value) = 0;													// 38 ||
		virtual float get_max_hp() = 0;																// 39 ||
		virtual bool set_hp_limit(float value) = 0;													// 40 ||
		virtual float get_hp_limit() = 0;															// 41 ||
		virtual bool set_hp_unk(float value) = 0;													// 42 ||
		virtual void get_hp_unk() = 0;																// 43 ||
		virtual void get_max_gravity() = 0;															// 44 ||
		virtual void get_gravity() = 0;																// 45 ||
		virtual int32_t function46(float a2, int32_t a3, int32_t a4, int32_t a5) = 0;				// 46 || Something with Bone System and a few packets
		virtual uint8_t function47(float a2, int32_t a3, int32_t a4) = 0;							// 47 || Calls same packet as above.
		virtual int32_t function48(float a2, float a3) = 0;											// 48
		virtual void function49() = 0;																// 49 ||
		virtual float get_sp() = 0;																	// 50 || C8
		virtual void function51() = 0;																// 51 || CC
		virtual float get_max_sp() = 0;																// 52 || D0	 
		virtual bool is_alive() = 0;																// 53 || Returns CEncyptedByte @ CActor + 356
		virtual void function054() = 0;
		virtual void function055() = 0;
		virtual void function056() = 0;
		virtual void function057() = 0;
		virtual void function058() = 0;
		virtual void function059() = 0;
		virtual void function060() = 0;
		virtual void function061() = 0;
		virtual void function062() = 0;
		virtual void function063() = 0;
		virtual void function064() = 0;
		virtual void function065() = 0;
		virtual void function066() = 0;
		virtual void function067() = 0;
		virtual void function068() = 0;
		virtual void function069() = 0;
		virtual void function070() = 0;
		virtual void function071() = 0;
		virtual void function072() = 0;
		virtual void function073() = 0;
		virtual void function074() = 0;
		virtual void function075() = 0;
		virtual void function076() = 0;
		virtual void function077() = 0;
		virtual void function078() = 0;
		virtual void function079() = 0;
		virtual void function080() = 0;
		virtual void function081() = 0;
		virtual void function082() = 0;
		virtual void function083() = 0;
		virtual void function084() = 0;
		virtual void function085() = 0;
		virtual void function086() = 0;
		virtual void function087() = 0;
		virtual void function088() = 0;
		virtual void function089() = 0;
		virtual void function090() = 0;
		virtual void function091() = 0;
		virtual void function092() = 0;
		virtual void function093() = 0;
		virtual void function094() = 0;
		virtual void function095() = 0;
		virtual void function096() = 0;
		virtual void function097() = 0;
		virtual void function098() = 0;
		virtual void function099() = 0;
		virtual void function100() = 0;
		virtual void function101() = 0;
		virtual void function102() = 0;
		virtual void function103() = 0;
		virtual void function104() = 0;
		virtual void function105() = 0;
		virtual void function106() = 0;
		virtual void function107() = 0;
		virtual void function108() = 0;
		virtual void function109() = 0;
		virtual void function110() = 0;
		virtual void function111() = 0;
		virtual void function112() = 0;
		virtual void function113() = 0;
		virtual void function114() = 0;
		virtual void function115() = 0;
		virtual void function116() = 0;
		virtual void function117() = 0;
		virtual void function118() = 0;
		virtual void function119() = 0;
		virtual void function120() = 0;
		virtual void function121() = 0;
		virtual void function122() = 0;
		virtual void function123() = 0;
		virtual void function124() = 0;
		virtual void function125() = 0;
		virtual void function126() = 0;
		virtual void function127() = 0;
		virtual void function128() = 0;
		virtual void function129() = 0;
		virtual void function130() = 0;
		virtual void function131() = 0;
		virtual uint8_t set_gender(uint8_t genderId) = 0;
		virtual uint8_t get_scene_state() = 0;
		virtual void function133() = 0;
		virtual void function134() = 0;
		virtual void function135() = 0;
		virtual void function136() = 0;
		virtual void function137() = 0;
		virtual void function138() = 0;
		virtual void function139() = 0;
		virtual void function140() = 0;
		virtual void function141() = 0;
		virtual void function142() = 0;
		virtual void function143() = 0;
		virtual void function144() = 0;
		virtual void function145() = 0;
		virtual void function146() = 0;
		virtual void function147() = 0;
		virtual void function148() = 0;
		virtual void function149() = 0;
		virtual void function150() = 0;
		int32_t ActorType; //0x0004
		CActorStateContainer* ActorStateContainer; //0x0008
		char pad_000C[16]; //0x000C
		CActorState* CurrentState; //0x001C
		CActorState* PreviousState; //0x0020
		char pad_0024[36]; //0x0024
		int32_t PlayerID; //0x0048
		int32_t SessionID; //0x004C
		std::string PlayerName; //0x0050
		std::int32_t* Team; //0x0068
		char pad_006C[4]; //0x006C
		CActorMesh* Mesh; //0x0070
		char pad_0074[164]; //0x0074
		void* CCollisionObject; //0x0118
		char pad_011C[52]; //0x011C
		AttackAttribute lastDamageTaken;
		char pad_0154[316]; //0x011C
		CWeaponSystem* WeaponSystem; //0x0290
		void* CActionSystem; //0x0294
		void* CCostumeSystem; //0x0298
	};
}