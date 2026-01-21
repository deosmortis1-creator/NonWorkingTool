// PatternScanner.cpp
#include "PatternScanner.h"
#include <Psapi.h>

PatternScanner::PatternScanner() {}

DWORD PatternScanner::FindPattern(const char* pattern, const char* mask) {
    MODULEINFO moduleInfo;
    GetModuleInformation(GetCurrentProcess(), GetModuleHandle(NULL), &moduleInfo, sizeof(MODULEINFO));

    DWORD base = (DWORD)moduleInfo.lpBaseOfDll;
    DWORD size = moduleInfo.SizeOfImage;

    return FindPatternInRange(base, base + size, pattern, mask);
}

DWORD PatternScanner::FindPatternInRange(DWORD start, DWORD end, const char* pattern, const char* mask) {
    size_t patternLength = strlen(mask);

    for (DWORD i = start; i < end - patternLength; i++) {
        bool found = true;

        for (size_t j = 0; j < patternLength; j++) {
            if (mask[j] != '?' && pattern[j] != *(char*)(i + j)) {
                found = false;
                break;
            }
        }

        if (found) {
            return i;
        }
    }

    return 0;
}

DWORD PatternScanner::FindPatternInModule(const char* module, const char* pattern, const char* mask) {
    HMODULE hModule = GetModuleHandleA(module);
    if (!hModule) return 0;

    MODULEINFO moduleInfo;
    GetModuleInformation(GetCurrentProcess(), hModule, &moduleInfo, sizeof(MODULEINFO));

    return FindPatternInRange((DWORD)moduleInfo.lpBaseOfDll,
        (DWORD)moduleInfo.lpBaseOfDll + moduleInfo.SizeOfImage,
        pattern, mask);
}

std::vector<DWORD> PatternScanner::FindPatterns(const char* pattern, const char* mask) {
    std::vector<DWORD> results;

    MODULEINFO moduleInfo;
    GetModuleInformation(GetCurrentProcess(), GetModuleHandle(NULL), &moduleInfo, sizeof(MODULEINFO));

    DWORD base = (DWORD)moduleInfo.lpBaseOfDll;
    DWORD size = moduleInfo.SizeOfImage;
    size_t patternLength = strlen(mask);

    for (DWORD i = base; i < base + size - patternLength; i++) {
        bool found = true;

        for (size_t j = 0; j < patternLength; j++) {
            if (mask[j] != '?' && pattern[j] != *(char*)(i + j)) {
                found = false;
                break;
            }
        }

        if (found) {
            results.push_back(i);
            i += patternLength; // Skip this pattern
        }
    }

    return results;
}

DWORD PatternScanner::GetBaseAddress() {
    return (DWORD)GetModuleHandle(NULL);
}

DWORD PatternScanner::GetModuleSize() {
    MODULEINFO moduleInfo;
    GetModuleInformation(GetCurrentProcess(), GetModuleHandle(NULL), &moduleInfo, sizeof(MODULEINFO));
    return moduleInfo.SizeOfImage;
}