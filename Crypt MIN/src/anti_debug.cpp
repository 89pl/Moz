#include "anti_debug.h"
#include <iostream>
#include <windows.h>
#include <tlhelp32.h>
#include <winternl.h>
#include <intrin.h>

#pragma comment(lib, "ntdll.lib")

void AntiDebug::checkForDebugger() {
    // Check for debugger via IsDebuggerPresent
    if (IsDebuggerPresent()) {
        std::cerr << "Debugger detected via IsDebuggerPresent" << std::endl;
        exit(1);
    }

    // Check for debugger via CheckRemoteDebuggerPresent
    HANDLE hProcess = GetCurrentProcess();
    BOOL isDebuggerPresent = FALSE;
    CheckRemoteDebuggerPresent(hProcess, &isDebuggerPresent);
    if (isDebuggerPresent) {
        std::cerr << "Debugger detected via CheckRemoteDebuggerPresent" << std::endl;
        exit(1);
    }

    // Check for debugger via NtQueryInformationProcess
    typedef NTSTATUS(NTAPI* pNtQueryInformationProcess)(
        HANDLE ProcessHandle,
        PROCESSINFOCLASS ProcessInformationClass,
        PVOID ProcessInformation,
        ULONG ProcessInformationLength,
        PULONG ReturnLength
        );

    pNtQueryInformationProcess NtQueryInformationProcess = (pNtQueryInformationProcess)GetProcAddress(
        GetModuleHandleA("ntdll.dll"), "NtQueryInformationProcess");

    if (NtQueryInformationProcess) {
        PROCESS_BASIC_INFORMATION pbi;
        NTSTATUS status = NtQueryInformationProcess(
            GetCurrentProcess(),
            ProcessBasicInformation,
            &pbi,
            sizeof(PROCESS_BASIC_INFORMATION),
            NULL);

        if (status == 0x00000000) {
            if (pbi.PebBaseAddress->BeingDebugged) {
                std::cerr << "Debugger detected via NtQueryInformationProcess" << std::endl;
                exit(1);
            }
        }
    }

    // Check for hardware breakpoints
    CONTEXT context;
    context.ContextFlags = CONTEXT_DEBUG_REGISTERS;
    if (GetThreadContext(GetCurrentThread(), &context)) {
        if (context.Dr0 != 0 || context.Dr1 != 0 || context.Dr2 != 0 || context.Dr3 != 0) {
            std::cerr << "Hardware breakpoints detected" << std::endl;
            exit(1);
        }
    }

    // Check for software breakpoints via INT 3
    __try {
        __asm {
            int 3
        }
    }
    __except (EXCEPTION_EXECUTE_HANDLER) {
        if (GetExceptionCode() == EXCEPTION_BREAKPOINT) {
            std::cerr << "Software breakpoint detected" << std::endl;
            exit(1);
        }
    }
}

void AntiDebug::checkForVirtualization() {
    // Check for virtualization via CPUID
    int info[4];
    __cpuid(info, 1);
    if (info[2] & (1 << 31)) {
        std::cerr << "Virtualization detected (VMX)" << std::endl;
        exit(1);
    }

    // Check for virtualization via hypervisor presence
    __cpuid(info, 0x40000000);
    if (info[2] != 0) {
        std::cerr << "Hypervisor detected" << std::endl;
        exit(1);
    }

    // Check for virtualization via timing attacks
    LARGE_INTEGER freq, start, end;
    QueryPerformanceFrequency(&freq);
    QueryPerformanceCounter(&start);

    // Simple timing check
    for (volatile int i = 0; i < 1000000; i++);

    QueryPerformanceCounter(&end);
    double elapsed = (end.QuadPart - start.QuadPart) * 1000.0 / freq.QuadPart;

    if (elapsed > 10.0) {
        std::cerr << "Possible virtualization detected (timing attack)" << std::endl;
        exit(1);
    }
}

void AntiDebug::checkForSandbox() {
    // Check for sandbox via process count
    HANDLE hSnapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (hSnapshot != INVALID_HANDLE_VALUE) {
        PROCESSENTRY32 pe32;
        pe32.dwSize = sizeof(PROCESSENTRY32);
        int processCount = 0;

        if (Process32First(hSnapshot, &pe32)) {
            do {
                processCount++;
            } while (Process32Next(hSnapshot, &pe32));
        }

        CloseHandle(hSnapshot);

        if (processCount < 20) {
            std::cerr << "Possible sandbox detected (low process count: " << processCount << ")" << std::endl;
            exit(1);
        }
    }

    // Check for sandbox via user activity
    LASTINPUTINFO lii;
    lii.cbSize = sizeof(LASTINPUTINFO);
    GetLastInputInfo(&lii);

    DWORD idleTime = GetTickCount() - lii.dwTime;
    if (idleTime > 3600000) { // 1 hour
        std::cerr << "Possible sandbox detected (high idle time: " << idleTime << "ms)" << std::endl;
        exit(1);
    }

    // Check for sandbox via screen resolution
    int screenWidth = GetSystemMetrics(SM_CXSCREEN);
    int screenHeight = GetSystemMetrics(SM_CYSCREEN);

    if (screenWidth < 1024 || screenHeight < 768) {
        std::cerr << "Possible sandbox detected (low resolution: " << screenWidth << "x" << screenHeight << ")" << std::endl;
        exit(1);
    }
}

void AntiDebug::obfuscateCode() {
    // Simple code obfuscation using pointer arithmetic and XOR
    unsigned char original[] = "This is a secret message";
    unsigned char obfuscated[32];
    unsigned char key = 0xAA;

    for (int i = 0; i < sizeof(original); i++) {
        obfuscated[i] = original[i] ^ key;
    }

    // Deobfuscate and use
    for (int i = 0; i < sizeof(original); i++) {
        obfuscated[i] = obfuscated[i] ^ key;
    }

    // Use the deobfuscated data
    std::string message(reinterpret_cast<char*>(obfuscated));
    std::cout << "Deobfuscated message: " << message << std::endl;
}