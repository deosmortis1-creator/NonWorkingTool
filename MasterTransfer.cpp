// MasterTransfer.cpp - FINAL FIXED VERSION
#include <Windows.h>
#include <stdio.h>
#include <conio.h>
#include <vector>
#include <string>
#include <detours.h>
#include <d3d9.h>

// Your existing headers
#include "S4League.h"
#include "CGameManager.h"
#include "CActor.h"
#include "CActorState.h"
#include "S4Constants.h"
#include "memory.h"

// Typedefs for hooking
typedef HRESULT(APIENTRY* tEndScene)(LPDIRECT3DDEVICE9);
tEndScene oEndScene = nullptr;

// Global pointers
namespace S4League {
    CGameManager* GameManager = nullptr;
    std::int32_t s4base = 0;
}

// Function pointers from the game
typedef void(__thiscall* tChangeSlot)(void*, int, int);
typedef void(__thiscall* tSetState)(S4League::CActor*, int, void*);
typedef int(__cdecl* tBC1080)();
typedef void(__thiscall* tD27270)(int);
typedef char(__stdcall* tEDEDB0)(int, int, DWORD*, char*, unsigned char*, int*, DWORD*, char*);
typedef void(__thiscall* tNetworkSend)(void*, int);
typedef void* (__cdecl* tGetNetworkManager)();
typedef void(__thiscall* tTeamChange)(void*, int, int);
typedef void* (__cdecl* tGetNetworkContext)();

// Function pointers
tChangeSlot pChangeSlot = nullptr;
tSetState pSetState = nullptr;
tBC1080 pBC1080 = nullptr;
tD27270 pD27270 = nullptr;
tEDEDB0 pEDEDB0 = nullptr;
tNetworkSend pNetworkSend = nullptr;
tGetNetworkManager pGetNetworkManager = nullptr;
tTeamChange pTeamChange = nullptr;
tGetNetworkContext pGetNetworkContext = nullptr;

// Our state
bool isInitialized = false;
bool isConsoleCreated = false;
std::vector<S4League::CActor*> playersList;
HANDLE hConsoleThread = nullptr;

// ============================================
// FORWARD DECLARATIONS
// ============================================
void InitializeFunctionPointers();
void UpdatePlayerList();
void ScanPlayersSafely();
DWORD FindNetworkContext();
void FixVisualBug(int yourDisplayId);
bool InitializeSelection(int displayId);
void PerformMasterTransfer(S4League::CActor* targetActor);
bool IsValidActor(S4League::CActor* actor);
DWORD WINAPI ConsoleThread(LPVOID);
void CreateConsole();
void ScanForOtherActors();  // ADDED THIS LINE

// ============================================
// MEMORY HELPER FUNCTIONS - SIMPLIFIED (NO __try/__except in C++ functions)
// ============================================

// Simple memory read without structured exception handling
DWORD SafeReadDWORD(DWORD address) {
    if (address < 0x10000 || address > 0x7FFFFFFF) return 0;

    MEMORY_BASIC_INFORMATION mbi;
    if (!VirtualQuery((LPCVOID)address, &mbi, sizeof(mbi))) {
        return 0;
    }

    if (mbi.State != MEM_COMMIT) return 0;

    DWORD protect = mbi.Protect;
    if (protect & PAGE_NOACCESS) return 0;

    // Use raw pointer access (this will cause access violation if invalid)
    return *(DWORD*)address;
}

void* SafeReadPointer(DWORD address) {
    if (address < 0x10000 || address > 0x7FFFFFFF) return nullptr;

    MEMORY_BASIC_INFORMATION mbi;
    if (!VirtualQuery((LPCVOID)address, &mbi, sizeof(mbi))) {
        return nullptr;
    }

    if (mbi.State != MEM_COMMIT) return nullptr;

    DWORD protect = mbi.Protect;
    if (protect & PAGE_NOACCESS) return nullptr;

    return *(void**)address;
}

int SafeReadInt(DWORD address) {
    if (address < 0x10000 || address > 0x7FFFFFFF) return 0;

    MEMORY_BASIC_INFORMATION mbi;
    if (!VirtualQuery((LPCVOID)address, &mbi, sizeof(mbi))) {
        return 0;
    }

    if (mbi.State != MEM_COMMIT) return 0;

    DWORD protect = mbi.Protect;
    if (protect & PAGE_NOACCESS) return 0;

    return *(int*)address;
}

char SafeReadChar(DWORD address) {
    if (address < 0x10000 || address > 0x7FFFFFFF) return 0;

    MEMORY_BASIC_INFORMATION mbi;
    if (!VirtualQuery((LPCVOID)address, &mbi, sizeof(mbi))) {
        return 0;
    }

    if (mbi.State != MEM_COMMIT) return 0;

    DWORD protect = mbi.Protect;
    if (protect & PAGE_NOACCESS) return 0;

    return *(char*)address;
}

bool IsReadable(DWORD address, size_t size = 4) {
    if (address < 0x10000 || address > 0x7FFFFFFF) return false;

    MEMORY_BASIC_INFORMATION mbi;
    if (!VirtualQuery((LPCVOID)address, &mbi, sizeof(mbi))) {
        return false;
    }

    if (mbi.State != MEM_COMMIT) return false;

    DWORD protect = mbi.Protect;
    if (protect & PAGE_NOACCESS) return false;

    return (protect & (PAGE_READONLY | PAGE_READWRITE | PAGE_EXECUTE_READ | PAGE_EXECUTE_READWRITE | PAGE_WRITECOPY)) != 0;
}

// Helper to check if an actor pointer is valid
bool IsValidActor(S4League::CActor* actor) {
    if (!actor) return false;

    DWORD addr = (DWORD)actor;
    if (addr < 0x10000000 || addr > 0x7FFFFFFF) return false;

    if (!IsReadable(addr, 0x100)) return false;

    return true;
}

// ============================================
// CONSOLE CREATION
// ============================================

void CreateConsole() {
    if (isConsoleCreated) return;

    AllocConsole();
    FILE* f;
    freopen_s(&f, "CONOUT$", "w", stdout);
    freopen_s(&f, "CONOUT$", "w", stderr);
    freopen_s(&f, "CONIN$", "r", stdin);

    SetConsoleTitleA("S4 Master Transfer - Hooked");

    printf("========================================\n");
    printf("      S4 MASTER TRANSFER - HOOKED\n");
    printf("========================================\n");

    isConsoleCreated = true;
}

// ============================================
// HOOK FUNCTIONS
// ============================================

// Get D3D9 Device
bool GetD3D9Device(void** pTable, size_t Size) {
    if (!pTable)
        return false;

    IDirect3D9* pD3D = Direct3DCreate9(D3D_SDK_VERSION);
    if (!pD3D)
        return false;

    D3DPRESENT_PARAMETERS d3dpp = {};
    d3dpp.SwapEffect = D3DSWAPEFFECT_DISCARD;
    d3dpp.hDeviceWindow = GetForegroundWindow();
    d3dpp.Windowed = TRUE;

    IDirect3DDevice9* pDummyDevice = nullptr;
    HRESULT hr = pD3D->CreateDevice(D3DADAPTER_DEFAULT, D3DDEVTYPE_HAL, d3dpp.hDeviceWindow,
        D3DCREATE_SOFTWARE_VERTEXPROCESSING, &d3dpp, &pDummyDevice);
    if (FAILED(hr) || !pDummyDevice) {
        pD3D->Release();
        return false;
    }

    memcpy(pTable, *(void***)pDummyDevice, Size);
    pDummyDevice->Release();
    pD3D->Release();
    return true;
}

// Hooked EndScene
HRESULT APIENTRY hkEndScene(LPDIRECT3DDEVICE9 pDevice) {
    if (!isInitialized) {
        // Get game base
        S4League::s4base = (std::int32_t)GetModuleHandle(0);

        // Wait for GameManager to be initialized (max 10 seconds)
        for (int i = 0; i < 100; i++) {
            DWORD gameManagerAddr = *(DWORD*)(S4League::s4base + 0x01242DFC);
            if (gameManagerAddr != 0) {
                S4League::GameManager = *(S4League::CGameManager**)(S4League::s4base + 0x01242DFC);
                if (S4League::GameManager && IsReadable((DWORD)S4League::GameManager, 0x200)) {
                    break;
                }
            }
            Sleep(100);
        }

        // Initialize function pointers
        InitializeFunctionPointers();

        isInitialized = true;

        // Start console thread
        if (!hConsoleThread) {
            hConsoleThread = CreateThread(NULL, 0, ConsoleThread, NULL, 0, NULL);
        }
    }

    return oEndScene(pDevice);
}

// ============================================
// FUNCTION DEFINITIONS
// ============================================

void InitializeFunctionPointers() {
    DWORD base = S4League::s4base;

    // Set function pointers from known addresses - UPDATED
    pChangeSlot = (tChangeSlot)(base + 0x799900);
    pSetState = (tSetState)(base + 0x118E20);
    pBC1080 = (tBC1080)(base + 0x00BC1080);
    pD27270 = (tD27270)(base + 0x00D27270);
    pEDEDB0 = (tEDEDB0)(base + 0x00EDEDB0);
    pNetworkSend = (tNetworkSend)(base + 0x00F73AF0);
    pGetNetworkManager = (tGetNetworkManager)(base + 0x004AE190);
    pTeamChange = (tTeamChange)(base + 0x00ED9E10);
    pGetNetworkContext = (tGetNetworkContext)(base + 0x00F73B40);
}

// ============================================
// PLAYER SCANNING FUNCTIONS
// ============================================

// ADDED: ScanForOtherActors function definition
void ScanForOtherActors() {
    printf("[DEBUG] Scanning for other actors...\n");

    // We'll try to find actors by looking for valid CActor structures
    // This is a simple scan that looks for patterns in memory

    DWORD searchStart = 0x10000000;
    DWORD searchEnd = 0x20000000;

    int actorsFound = 0;

    // Look for potential CActor structures
    for (DWORD addr = searchStart; addr < searchEnd; addr += 4) {
        // Skip if not readable
        if (!IsReadable(addr, 0x100)) continue;

        // Check if this looks like a CActor
        // 1. Check PlayerID field (offset 0x48)
        int playerId = SafeReadInt(addr + 0x48);
        if (playerId <= 0 || playerId > 999999) continue;

        // 2. Check that it's not already in our list
        bool alreadyFound = false;
        for (auto actor : playersList) {
            if ((DWORD)actor == addr) {
                alreadyFound = true;
                break;
            }
        }
        if (alreadyFound) continue;

        // 3. Check if vtable looks valid
        DWORD vtable = SafeReadDWORD(addr);
        if (vtable < 0x10000000 || vtable > 0x7FFFFFFF) continue;

        // 4. Check ActorType field (offset 0x4 in CActor)
        int actorType = SafeReadInt(addr + 0x4);
        if (actorType < 0 || actorType > 100) continue;

        // Looks like a valid actor!
        S4League::CActor* actor = (S4League::CActor*)addr;
        playersList.push_back(actor);
        actorsFound++;

        printf("[DEBUG] Found actor at 0x%08X (ID: %d, Type: %d)\n", addr, playerId, actorType);

        // Limit to prevent scanning forever
        if (actorsFound >= 15) break;
    }

    printf("[DEBUG] Total actors found via scanning: %d\n", actorsFound);
}

void UpdatePlayerList() {
    playersList.clear();

    if (!S4League::GameManager) {
        printf("[ERROR] GameManager not initialized!\n");
        return;
    }

    printf("[DEBUG] GameManager: 0x%p\n", S4League::GameManager);
    printf("[DEBUG] Checking LocalActor...\n");

    // Check if we have a local actor
    if (S4League::GameManager->LocalActor) {
        S4League::CActor* localActor = S4League::GameManager->LocalActor;

        printf("[DEBUG] Local Actor found at: 0x%p\n", localActor);
        printf("[DEBUG] Local Actor ID: %d\n", localActor->PlayerID);
        printf("[DEBUG] Local Actor Name: %s\n", localActor->PlayerName.c_str());

        // Add local actor to list
        playersList.push_back(localActor);

        // Now try to find other actors
        ScanForOtherActors();
    }
    else {
        printf("[ERROR] No Local Actor found!\n");
    }

    printf("[DEBUG] Total players in list: %d\n", playersList.size());
}

void ScanPlayersSafely() {
    playersList.clear();

    if (!S4League::GameManager) {
        printf("GameManager not available\n");
        return;
    }

    printf("[DEBUG] Scanning using direct memory access...\n");

    // Get TeamManager from GameManager (offset 0x1C)
    DWORD gameMgrAddr = (DWORD)S4League::GameManager;
    DWORD teamManagerAddr = gameMgrAddr + 0x1C;

    printf("[DEBUG] GameManager: 0x%08X\n", gameMgrAddr);
    printf("[DEBUG] TeamManager offset: 0x%08X\n", teamManagerAddr);

    // Read TeamManager pointer
    DWORD teamManagerPtr = SafeReadDWORD(teamManagerAddr);
    printf("[DEBUG] TeamManager pointer: 0x%08X\n", teamManagerPtr);

    if (!teamManagerPtr) {
        printf("[ERROR] TeamManager is null\n");
        return;
    }

    // The TeamManager structure has teams vector at offset 0x4
    DWORD teamsVectorAddr = teamManagerPtr + 0x4;
    printf("[DEBUG] Teams vector address: 0x%08X\n", teamsVectorAddr);

    // Read teams vector data (start, end, capacity)
    DWORD teamsStart = SafeReadDWORD(teamsVectorAddr);
    DWORD teamsEnd = SafeReadDWORD(teamsVectorAddr + 4);

    printf("[DEBUG] Teams start: 0x%08X\n", teamsStart);
    printf("[DEBUG] Teams end: 0x%08X\n", teamsEnd);

    if (!teamsStart || !teamsEnd || teamsStart >= teamsEnd) {
        printf("[ERROR] Invalid teams vector\n");
        return;
    }

    int teamCount = (teamsEnd - teamsStart) / 4; // Each pointer is 4 bytes
    printf("[DEBUG] Team count: %d\n", teamCount);

    for (int teamIdx = 0; teamIdx < teamCount; teamIdx++) {
        DWORD teamPtrAddr = teamsStart + (teamIdx * 4);
        DWORD teamPtr = SafeReadDWORD(teamPtrAddr);

        printf("[DEBUG] Team %d pointer: 0x%08X\n", teamIdx, teamPtr);

        if (!teamPtr) continue;

        // Players vector is at teamPtr + 0x20
        DWORD playersVectorAddr = teamPtr + 0x20;
        DWORD playersStart = SafeReadDWORD(playersVectorAddr);
        DWORD playersEnd = SafeReadDWORD(playersVectorAddr + 4);

        printf("[DEBUG] Team %d players start: 0x%08X, end: 0x%08X\n", teamIdx, playersStart, playersEnd);

        if (!playersStart || !playersEnd || playersStart >= playersEnd) continue;

        int playerCount = (playersEnd - playersStart) / 4;
        printf("[DEBUG] Team %d player count: %d\n", teamIdx, playerCount);

        for (int playerIdx = 0; playerIdx < playerCount; playerIdx++) {
            DWORD actorPtrAddr = playersStart + (playerIdx * 4);
            DWORD actorPtr = SafeReadDWORD(actorPtrAddr);

            if (!actorPtr || actorPtr < 0x10000000) continue;

            S4League::CActor* actor = (S4League::CActor*)actorPtr;

            // Verify actor
            int playerId = SafeReadInt(actorPtr + 0x48);

            if (playerId <= 0) continue;

            playersList.push_back(actor);

            printf("  [%d] Actor at 0x%08X (ID: %d) - Team: %d\n",
                playersList.size() - 1, actorPtr, playerId, teamIdx);
        }
    }

    printf("[DEBUG] Total players found: %d\n", playersList.size());
}

// ============================================
// NETWORK AND TRANSFER FUNCTIONS
// ============================================

DWORD FindNetworkContext() {
    // Try multiple known addresses
    DWORD addresses[] = {
        S4League::s4base + 0x01642E00,
        S4League::s4base + 0x01643078,
        S4League::s4base + 0x01644AB8,
        0
    };

    for (int i = 0; addresses[i] != 0; i++) {
        DWORD context = SafeReadDWORD(addresses[i]);
        if (context && IsReadable(context, 0x100)) {
            printf("[DEBUG] NetworkContext found at 0x%08X (from 0x%08X)\n", context, addresses[i]);
            return context;
        }
    }

    // Try to get from function
    if (pGetNetworkContext) {
        void* context = pGetNetworkContext();
        if (context) {
            printf("[DEBUG] NetworkContext from function: 0x%p\n", context);
            return (DWORD)context;
        }
    }

    return 0;
}

// Safe wrapper for team change
void SafeTeamChange(int teamId) {
    printf("[DEBUG] Attempting team change to team %d\n", teamId);

    if (!pTeamChange) {
        printf("[ERROR] pTeamChange not initialized\n");
        return;
    }

    // Get NetworkManager
    if (!pGetNetworkManager) {
        printf("[ERROR] pGetNetworkManager not initialized\n");
        return;
    }

    void* networkMgr = pGetNetworkManager();
    printf("[DEBUG] NetworkManager: 0x%p\n", networkMgr);

    if (!networkMgr) {
        printf("[ERROR] NetworkManager is null\n");
        return;
    }

    // Call team change function
    printf("[DEBUG] Calling pTeamChange(0x%p, %d, 1)...\n", networkMgr, teamId);
    pTeamChange(networkMgr, teamId, 1);

    printf("[SUCCESS] Team change called\n");
}

bool InitializeSelection(int displayId) {
    printf("[DEBUG] InitializeSelection called for ID: %d\n", displayId);

    if (!pEDEDB0) {
        printf("[ERROR] pEDEDB0 not initialized\n");
        return false;
    }

    void* networkMgr = nullptr;
    if (pGetNetworkManager) {
        networkMgr = pGetNetworkManager();
    }

    if (!networkMgr) {
        printf("[ERROR] NetworkManager not found\n");
        return false;
    }

    printf("[DEBUG] NetworkManager: 0x%p\n", networkMgr);

    DWORD displayIdParts[2] = { (DWORD)displayId, 0 };
    char param4 = 1;
    unsigned char param5 = 0;
    int param6 = 0;
    DWORD a7Buffer[6] = { 0 };
    a7Buffer[5] = 0;
    char param8 = 0;

    printf("[DEBUG] Calling pEDEDB0...\n");
    char result = pEDEDB0((int)networkMgr, 0, displayIdParts, &param4, &param5, &param6, a7Buffer, &param8);
    printf("[DEBUG] pEDEDB0 returned: %d\n", result);
    return (result == 1);
}

void PerformMasterTransfer(S4League::CActor* targetActor) {
    if (!targetActor) {
        printf("[ERROR] Invalid target actor\n");
        return;
    }

    printf("\n=== STARTING MASTER TRANSFER ===\n");
    printf("Target: %s (ID: %d)\n", targetActor->PlayerName.c_str(), targetActor->PlayerID);

    // Step 1: Initialize selection
    if (!InitializeSelection(targetActor->PlayerID)) {
        printf("[ERROR] Failed to initialize selection\n");
        return;
    }

    Sleep(200);

    // Step 2: Call BC1080
    if (!pBC1080) {
        printf("[ERROR] pBC1080 not initialized\n");
        return;
    }

    printf("[DEBUG] Calling BC1080...\n");
    int bcResult = pBC1080();
    printf("[DEBUG] BC1080 returned: 0x%08X\n", bcResult);

    if (bcResult == 0) {
        printf("[WARNING] BC1080 returned 0, retrying...\n");
        Sleep(500);
        bcResult = pBC1080();
        printf("[DEBUG] BC1080 (retry) returned: 0x%08X\n", bcResult);

        if (bcResult == 0) {
            printf("[ERROR] BC1080 failed completely\n");
            return;
        }
    }

    // Step 3: Call D27270
    if (!pD27270) {
        printf("[ERROR] pD27270 not initialized\n");
        return;
    }

    printf("[DEBUG] Calling D27270 with param: 0x%08X\n", bcResult);
    pD27270(bcResult);
    printf("[DEBUG] D27270 called successfully\n");

    Sleep(150);

    // Step 4: Get NetworkContext and send packets
    DWORD networkContext = FindNetworkContext();
    if (!networkContext) {
        printf("[ERROR] NetworkContext not found\n");
        return;
    }

    printf("[DEBUG] NetworkContext: 0x%08X\n", networkContext);

    if (!pNetworkSend) {
        printf("[ERROR] pNetworkSend not initialized\n");
        return;
    }

    // Send packets
    printf("[DEBUG] Sending packet 32784...\n");
    pNetworkSend((void*)networkContext, 32784);
    printf("[DEBUG] Packet 32784 sent\n");

    Sleep(150);

    printf("[DEBUG] Sending packet 1...\n");
    pNetworkSend((void*)networkContext, 1);
    printf("[DEBUG] Packet 1 sent\n");

    Sleep(100);

    printf("[DEBUG] Sending packet 17...\n");
    pNetworkSend((void*)networkContext, 17);
    printf("[DEBUG] Packet 17 sent\n");

    printf("\n🎉 MASTER TRANSFER COMPLETE!\n");
    printf("Target %s should now be master.\n", targetActor->PlayerName.c_str());
}

// ============================================
// CONSOLE MENU THREAD
// ============================================

DWORD WINAPI ConsoleThread(LPVOID) {
    // Wait for initialization
    while (!isInitialized) {
        Sleep(100);
    }

    // Create console
    CreateConsole();

    printf("[INFO] Initialization complete!\n");
    printf("[INFO] Game Base: 0x%08X\n", S4League::s4base);
    printf("[INFO] GameManager: 0x%p\n", S4League::GameManager);

    while (true) {
        system("cls");

        printf("================================\n");
        printf("   S4 MASTER TRANSFER - HOOKED\n");
        printf("================================\n");
        printf("Players found: %d\n", playersList.size());

        if (playersList.empty()) {
            printf("\n[INFO] No players found. Make sure you're in a game room.\n");
        }
        else {
            for (size_t i = 0; i < playersList.size(); i++) {
                S4League::CActor* actor = playersList[i];
                if (actor && IsValidActor(actor)) {
                    printf("  [%d] %s (ID: %d)\n",
                        i, actor->PlayerName.c_str(), actor->PlayerID);
                }
            }
        }

        printf("\nOptions:\n");
        printf("1. Refresh player list (simple)\n");
        printf("2. Refresh player list (advanced scan)\n");
        printf("3. Transfer master to first player\n");
        printf("4. Transfer master to selected player\n");
        printf("5. Test team change to Alpha\n");
        printf("6. Test team change to Beta\n");
        printf("7. Debug: Print LocalActor info\n");
        printf("0. Exit\n");
        printf("\nChoice: ");

        int choice = _getch() - '0';

        switch (choice) {
        case 1:
            printf("\n[INFO] Simple scan...\n");
            UpdatePlayerList();
            break;

        case 2:
            printf("\n[INFO] Advanced scan...\n");
            ScanPlayersSafely();
            break;

        case 3:
            if (!playersList.empty() && IsValidActor(playersList[0])) {
                PerformMasterTransfer(playersList[0]);
            }
            break;

        case 4:
            if (!playersList.empty()) {
                printf("\nSelect player (0-%d): ", playersList.size() - 1);
                int playerChoice = _getch() - '0';
                if (playerChoice >= 0 && playerChoice < (int)playersList.size() &&
                    IsValidActor(playersList[playerChoice])) {
                    PerformMasterTransfer(playersList[playerChoice]);
                }
            }
            break;

        case 5:
            printf("\n[INFO] Changing to Team Alpha...\n");
            SafeTeamChange(0);
            break;

        case 6:
            printf("\n[INFO] Changing to Team Beta...\n");
            SafeTeamChange(1);
            break;

        case 7:
            if (S4League::GameManager && S4League::GameManager->LocalActor) {
                S4League::CActor* local = S4League::GameManager->LocalActor;
                printf("\n[DEBUG] Local Actor Info:\n");
                printf("  Address: 0x%p\n", local);
                printf("  PlayerID: %d\n", local->PlayerID);
                printf("  Name: %s\n", local->PlayerName.c_str());
                printf("  Team: 0x%p\n", local->Team);
            }
            else {
                printf("\n[ERROR] Local actor not found\n");
            }
            break;

        case 0:
            printf("\n[INFO] Exiting...\n");
            if (isConsoleCreated) {
                FreeConsole();
            }
            return 0;
        }

        printf("\nPress any key to continue...");
        _getch();
    }

    return 0;
}

// ============================================
// DLL MAIN
// ============================================

BOOL APIENTRY DllMain(HMODULE hModule, DWORD reason, LPVOID) {
    if (reason == DLL_PROCESS_ATTACH) {
        DisableThreadLibraryCalls(hModule);

        // Hook DirectX
        void* d3d9Device[119];
        if (GetD3D9Device(d3d9Device, sizeof(d3d9Device))) {
            oEndScene = (tEndScene)DetourFunction((PBYTE)d3d9Device[42], (PBYTE)hkEndScene);
        }

        // Start console thread
        hConsoleThread = CreateThread(NULL, 0, ConsoleThread, NULL, 0, NULL);
    }
    else if (reason == DLL_PROCESS_DETACH) {
        if (oEndScene) {
            DetourRemove((PBYTE)oEndScene, (PBYTE)hkEndScene);
        }

        if (hConsoleThread) {
            TerminateThread(hConsoleThread, 0);
            CloseHandle(hConsoleThread);
        }

        if (isConsoleCreated) {
            FreeConsole();
        }
    }

    return TRUE;
}