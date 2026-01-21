// MemoryHelper.h
#pragma once
#include <Windows.h>
#include <vector>

class MemoryHelper {
public:
    template<typename T>
    static T Read(DWORD address) {
        __try {
            return *(T*)address;
        }
        __except (EXCEPTION_EXECUTE_HANDLER) {
            return T();
        }
    }

    template<typename T>
    static bool Write(DWORD address, T value) {
        DWORD oldProtect;
        if (VirtualProtect((LPVOID)address, sizeof(T), PAGE_READWRITE, &oldProtect)) {
            __try {
                *(T*)address = value;
                VirtualProtect((LPVOID)address, sizeof(T), oldProtect, &oldProtect);
                return true;
            }
            __except (EXCEPTION_EXECUTE_HANDLER) {
                VirtualProtect((LPVOID)address, sizeof(T), oldProtect, &oldProtect);
                return false;
            }
        }
        return false;
    }

    static bool IsValidPtr(void* ptr);
};