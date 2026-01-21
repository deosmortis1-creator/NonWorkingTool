#pragma once
#include "globals.h"














namespace S4League
{
	enum class ClientWeapon : std::int32_t
	{
		SpyDagger = 6
	};
	enum class HeartbeatType : std::int32_t
	{
		None = 0,
		Normal = 1,
		Report = 2,
		HashKeyCheck = 11,
		P2PMessage = 25
	};

	enum class DetectionReportType : std::int32_t
	{
		None = 0,
		Debugger = 1,
		MemoryModification = 2,
		HPHack = 3,
		SPHack = 4
	};
	enum class ChatType : std::int32_t
	{
		Whisper = 0,
		Total,
		Team,
		Clan,
		None
	};
	enum class GameEventMessage : std::int8_t
	{
		ChangedTeamTo = 1,
		EnteredRoom = 2,
		LeftRoom = 3,
		Kicked = 4,
		MasterAFK = 5,
		AFK = 6,
		KickedByModerator = 7,
		BallReset = 8,
		StartGame = 9,
		TouchdownAlpha = 10,
		TouchdownBeta = 11,
		ChatMessage = 13,
		TeamMessage = 14,
		ResetRound = 15,
		NextRoundIn = 16,
		ResultIn = 17,
		HalfTimeIn = 18,
		RespawnIn = 21,
		GodmodeForXSeconds = 22,
		PlayerRatioMsgBox = 23,
		CantStartGame = 24,
		UserEntering = 25,
		UserNotReady = 26,
		RoomModeIsChanging = 27,
		ChaserIn = 28
	};
	enum class ClientActorState : std::int32_t
	{
		Spectate = 0,
		Ghost,
		Respawn,
		Wait,
		StandBy,
		SelectByWeapon,
		SelectByWeapon2,
		Sit,
		Jump,
		BoundJump,
		Fall,
		Dodge,
		Dodge2,
		Stun,
		Down,
		StandUp,
		Blow,
		BoundBlow,
		SelectByWeapon3,
		Stun2,
		DownDamage,
		FastRun,
		Dodge3,
		Dodge4,
		Jump2,
		SelectByWeapon4,
		SocialAction,
		ResultAction,
		Death,
		Idle,
		Destruction,
		SkillFly,
		SkillAnchoring,
		SkillStealth,
		SkillShield,
		SkillWallCreation,
		SkillBind,
		SkillMetallic,
		SkillBerserk,
		SelectByWeapon5,
		SelectByWeapon6,
		SelectByWeapon7,
		SelectByWeapon8,
		SelectByWeapon9,
		SelectByWeapon10,
		SelectByWeapon11,
		SelectByWeapon12,
		SelectByWeapon13,
		SelectByWeapon14,
		SelectByWeapon15,
		SelectByWeapon16,
		SelectByWeapon17,
		ArcadeResultAction,
		StandBy2,
		SelectByWeapon18,
		SelectByWeapon19,
		SelectByWeapon20,
		SelectByWeapon21,
		Stiffen,
		SkillSpy,
		SkillMPBurn,
		SkillInstantDeath,
		UpperCut
	};
	enum class AttackAttribute : std::int32_t
	{
		PlasmaSwordCritical = 1,
		PlasmaSwordStandWeak,
		PlasmaSwordStandStrong,
		PlasmaSwordAttack2Weak,
		PlasmaSwordAttack2,
		PlasmaSwordJumpCritical,
		PlasmaSwordJump,
		SubmachineGun,
		MachineGunLower,
		MachineGunMiddle,
		MachineGunUpper,
		AimedShot,
		AimedShot2,
		MineLauncher,
		MindEnergy,
		SentryGunMachineGun,
		BoundBlow,
		KillOneSelf,
		SentiWallWave,
		SentiNelWave,
		Revolver,
		CannonadeShot,
		CannonadeShot2,
		CounterSwordCounterCritical,
		CounterSwordCounterAttack,
		CounterSwordCritical,
		CounterSwordAttack1,
		CounterSwordAttack2,
		CounterSwordAttack3,
		CounterSwordAttack4,
		CounterSwordJumpDash,
		MindStormAttack1,
		MindStormAttack2,
		Smg2,
		BatSwordStandWeak,
		BatSwordStandStrong,
		BatSwordAttack2Weak,
		BatSwordAttack2,
		BatSwordCritical,
		BatSwordJumpCritical,
		BatSwordJump,
		KatanaSwordCritical,
		KatanaSwordAttack1,
		KatanaSwordAttack2,
		KatanaSwordAttack3,
		KatanaSwordAttack4,
		KatanaSwordJumpCritical,
		KatanaSwordJump,
		CardAttack1,
		CardAttack2,
		CardAttack3,
		Mg2,
		AssassinClaw,
		Smg3,
		Revolver2,
		Smg4,
		Smg3Gun,
		Smg3Sword,
		SpyDaggerCritical,
		SpyDaggerAttack1,
		SpyDaggerAttack2,
		SpydaggerAttack3,
		SpyDaggerJumpCritical,
		SpyDaggerJump,
		DoubleSwordCritical,
		DoubleSwordAttack1,
		DoubleSwordAttack2,
		DoubleSwordAttack3,
		DoubleSwordAttack4,
		DoubleSwordJumpDash,
		Airgun,
		Smg2Homing,
		EarthBomber,
		LightBomber,
		ChainLightGun,
		SparkRifle,
		ChainLightGunExplosion,
		BossVirusKnuckle,
		BossVirusSmoke,
		BossVirusExplosion,
		BossVirusStun,
		BossShotaKnuckle,
		BossShotaAssault,
		BossShotaLaser,
		TRAAttack1,
		TRBAttack1Left,
		TRBAttack1Right,
		VirusAttack1,
		TRAAttack2Left,
		TRAAttack2Right,
		TRBAttack2,
		TrabigExplosion,
		TeamChange
	};
	enum class ClientGameRule : std::int32_t
	{
		Deathmatch = 1,
		Touchdown = 2,
		Survival = 3,
		Practice = 4,
		Tutorial = 5,
		SemiTouchdown = 6,
		Arcade = 7,
		Chaser = 8,
		BattleRoyal = 9,
		Captain = 10,
		Siege = 11,
		Horde = 12,
		Challenge = 13,
		Random = 14
	};

}