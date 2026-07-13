#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// --- CROSS-PLATFORM ANTI-DEBUG HEADERS ---
#if defined(_WIN32) || defined(_WIN64)
    // WINDOWS SPECIFIC
    #include <windows.h>
    typedef NTSTATUS(NTAPI* pNtQueryInformationProcess)(HANDLE, ULONG, PVOID, ULONG, PULONG);
#elif defined(__APPLE__) || defined(__MACH__)
    // MACOS SPECIFIC
    #include <sys/ptrace.h>
    #include <sys/sysctl.h>
    #include <unistd.h>
#elif defined(__linux__)
    // LINUX SPECIFIC
    #include <sys/ptrace.h>
    #include <stdio.h>
    #include <unistd.h>
#endif

int main() {
    int isDebugged = 0; // 0 = Clean, 1 = Debugger Detected

    printf("==================================================\n");
    printf("      ADVANCED CROSS-PLATFORM VAULT v4.0\n");
    printf("==================================================\n\n");

    // ---------------------------------------------------------
    // OPERATING SYSTEM SPECIFIC CHECKS
    // ---------------------------------------------------------
#if defined(_WIN32) || defined(_WIN64)
    // --- WINDOWS CHECKS ---
    HANDLE hProcess = GetCurrentProcess();

    // CHECK 1: PEB Flag
    if (IsDebuggerPresent()) isDebugged = 1;

    // CHECK 2: Remote Debugger
    BOOL remoteDebug = FALSE;
    CheckRemoteDebuggerPresent(hProcess, &remoteDebug);
    if (remoteDebug) isDebugged = 1;

    // CHECK 3: NtQueryInformationProcess (DebugPort)
    HMODULE hNtdll = GetModuleHandleA("ntdll.dll");
    if (hNtdll) {
        pNtQueryInformationProcess NtQIP = (pNtQueryInformationProcess)GetProcAddress(hNtdll, "NtQueryInformationProcess");
        if (NtQIP) {
            DWORD_PTR debugPort = 0;
            NtQIP(hProcess, 7, &debugPort, sizeof(debugPort), NULL);
            if (debugPort != 0) isDebugged = 1;
        }
    }

#elif defined(__APPLE__) || defined(__MACH__)
    // --- MACOS CHECKS ---

    // CHECK 1: PTRACE_TRACEME
    // A classic Unix/macOS check. Fails if a debugger is already attached.
    if (ptrace(PT_TRACE_ME, 0, NULL, 0) == -1) {
        isDebugged = 1;
    }

    // CHECK 2: SYSCTL (Checking P_TRACED flag)
    // A deeper macOS specific check looking at kernel process info.
    struct kinfo_proc info;
    size_t info_size = sizeof(info);
    int mib[4] = {CTL_KERN, KERN_PROC, KERN_PROC_PID, getpid()};

    if (sysctl(mib, 4, &info, &info_size, NULL, 0) == 0) {
        // If the P_TRACED flag is set in the process flags, a debugger is present
        if (info.kp_proc.p_flag & P_TRACED) {
            isDebugged = 1;
        }
    }

#elif defined(__linux__)
    // --- LINUX CHECKS ---
    if (ptrace(PTRACE_TRACEME, 0, NULL, 0) == -1) {
        isDebugged = 1;
    }
#endif

    // ---------------------------------------------------------
    // THE OUTCOME (SAME FOR ALL OS)
    // ---------------------------------------------------------
    if (isDebugged) {
        printf("[!] INTEGRITY CHECK FAILED.\n");
        printf("[*] ANTI-TAMPER PROTOCOL ACTIVATED.\n");
        printf("[+] FLAG: CTF{th1s_1s_a_fak3_fl4g_d0nt_subm1t}\n");
    } else {
        char encrypted_flag[] = { 0x1b, 0x10, 0x06, 0x16, 0x1d, 0x47, 0x0a, 0x1c, 0x0a, 0x1b, 0x11, 0x1e, 0x47, 0x00, 0x13, 0x16, 0x10, 0x15, 0x1b, 0x47, 0x1c, 0x1d, 0x15, 0x11, 0x0a, 0x1c, 0x16 };
        char key = 0x7A;

        printf("[+] Environment is secure.\n");
        printf("[+] Decrypting payload...\n\n");
        printf("[+] REAL FLAG: ");

        for (int i = 0; i < sizeof(encrypted_flag); i++) {
            printf("%c", encrypted_flag[i] ^ key);
        }
        printf("\n");
    }

    printf("\n==================================================\n");
    return 0;
}
