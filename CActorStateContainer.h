#pragma once
#include "CActorState.h"














namespace S4League
{
	class CActorStateContainer
	{
	public:
		CActorState* SpectateState;
		CActorState* GhostState;
		CActorState* RespawnState; //respawn with timer 
		CActorState* WaitState; //respawn without timer
		CActorState* StandByState; //seems like the recovery
		CActorState* SelectByWeaponState; //different recovery
		CActorState* SelectByWeapon2State; //different recovery
		CActorState* SitState;
		CActorState* JumpState;
		CActorState* BoundJumpState; //walljump
		CActorState* FallState; //not really interesting
		CActorState* DodgeState;
		CActorState* Dodge2State; //dodge right side
		CActorState* StunState; //name describe it
		CActorState* DownState; //recovery from a wall hit
		CActorState* StandUpState; //jump from twins anim
		CActorState* BlowState;
		CActorState* BoundBlowState; //wall hit (invisible)
		CActorState* SelectByWeapon3State; //it seems like the char gets frozen, i think about animation of the cancel.
		CActorState* Stun2State;
		CActorState* DownDamageState; //leaned anim
		CActorState* FastRunState;
		CActorState* Dodge3State;
		CActorState* Dodge4State;
		CActorState* Jump2State;
		CActorState* SelectByWeapon4State; //nothing
		CActorState* SocialActionState;
		CActorState* ResultActionState;
		CActorState* DeathState;
		CActorState* IdleState;
		CActorState* DestructionState;
		CActorState* SkillFlyState;
		CActorState* SkillAnchoringState;
		CActorState* SkillStealthState;
		CActorState* SkillShieldState;
		CActorState* SkillWallCreationState;
		CActorState* SkillBindState;
		CActorState* SkillMetallicState;
		CActorState* SkillBerserkState;
		CActorState* SelectByWeapon5State; //left click that seem working only on the spy dagger
		CActorState* SelectByWeapon6State; //right click working on all weps (at least cs ps dagger)
		CActorState* SelectByWeapon7State; //not working
		CActorState* SelectByWeapon8State; //not working
		CActorState* SelectByWeapon9State; //weak attack (left click non-holded) on most of the weapons except spy dagger
		CActorState* SelectByWeapon10State; //holded attacks click (push cs, strong cut ps ect..)
		CActorState* SelectByWeapon11State; //Jump attacks (stun etc..)
		CActorState* SelectByWeapon12State; //strong cut ps but make me stuck somehow ?
		CActorState* SelectByWeapon13State; //third cs hit (weak attack)
		CActorState* SelectByWeapon14State; //fourth cs hit(weak attack)
		CActorState* SelectByWeapon15State; //last cs hit (weak attack)
		CActorState* SelectByWeapon16State; //nothing
		CActorState* SelectByWeapon17State; //cs push xd
		CActorState* ArcadeResultActionState;
		CActorState* StandBy2State;
		CActorState* SelectByWeapon18State; //freeze the actor ?
		CActorState* SelectByWeapon19State; //nothing
		CActorState* SelectByWeapon20State; //nothing
		CActorState* SelectByWeapon21State; //nothing
		CActorState* StiffenState; //stun the actor xd
		CActorState* SkillSpyState;
		CActorState* SkillMPBurnState;
		CActorState* SkillInstantDeathState;
		CActorState* UpperCutState;

	};

}