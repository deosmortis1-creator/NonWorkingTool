// PatternScanner.h
#pragma once
#include <Windows.h>
#include <vector>

class PatternScanner {
public:
    PatternScanner();

    static DWORD FindPattern(const char* pattern, const char* mask);
    static DWORD FindPatternInRange(DWORD start, DWORD end, const char* pattern, const char* mask);
    static DWORD FindPatternInModule(const char* module, const char* pattern, const char* mask);
    static std::vector<DWORD> FindPatterns(const char* pattern, const char* mask);

    static DWORD GetBaseAddress();
    static DWORD GetModuleSize();
};