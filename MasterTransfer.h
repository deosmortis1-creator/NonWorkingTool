// MasterTransfer.h
#pragma once
#include "S4League.h"
#include "CGameManager.h"

// Function declarations
void InitializeFunctionPointers();
void UpdatePlayerList();
void ScanPlayersSafely();
DWORD FindNetworkContext();
void FixVisualBug(int yourDisplayId);
bool InitializeSelection(int displayId);
void PerformMasterTransfer(S4League::CActor* targetActor);
bool IsValidActor(S4League::CActor* actor);
DWORD WINAPI ConsoleThread(LPVOID);

// Memory functions
DWORD SafeReadDWORD(DWORD address);
void* SafeReadPointer(DWORD address);
int SafeReadInt(DWORD address);
bool SafeWriteDWORD(DWORD address, DWORD value);
bool IsReadable(DWORD address, size_t size = 4);