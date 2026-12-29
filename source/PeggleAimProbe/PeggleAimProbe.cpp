#define WIN32_LEAN_AND_MEAN
#include <windows.h>

#include <stdio.h>

namespace {

enum ProbeStatus
{
    PROBE_STATUS_MATCH = 0,
    PROBE_STATUS_NOT_PE32 = 1,
    PROBE_STATUS_TIMESTAMP_MISMATCH = 2,
    PROBE_STATUS_IMAGE_SIZE_MISMATCH = 3,
    PROBE_STATUS_HOST_UNAVAILABLE = 4,
    PROBE_STATUS_MALFORMED_PE = 5
};

const DWORD EXPECTED_TIMESTAMP = 0x469B8AA5;
const DWORD EXPECTED_SIZE_OF_IMAGE = 0x2F1000;

ProbeStatus gStatus = PROBE_STATUS_HOST_UNAVAILABLE;

ProbeStatus VerifyHostBuild()
{
    HMODULE host = GetModuleHandleA(NULL);
    if (host == NULL)
        return PROBE_STATUS_HOST_UNAVAILABLE;

    unsigned char* image = reinterpret_cast<unsigned char*>(host);
    IMAGE_DOS_HEADER* dos = reinterpret_cast<IMAGE_DOS_HEADER*>(image);
    if (dos->e_magic != IMAGE_DOS_SIGNATURE)
        return PROBE_STATUS_MALFORMED_PE;

    __try
    {
        IMAGE_NT_HEADERS* nt =
            reinterpret_cast<IMAGE_NT_HEADERS*>(image + dos->e_lfanew);
        if (nt->Signature != IMAGE_NT_SIGNATURE)
            return PROBE_STATUS_MALFORMED_PE;

        if (nt->FileHeader.Machine != IMAGE_FILE_MACHINE_I386 ||
            nt->OptionalHeader.Magic != IMAGE_NT_OPTIONAL_HDR32_MAGIC)
        {
            return PROBE_STATUS_NOT_PE32;
        }

        if (nt->FileHeader.TimeDateStamp != EXPECTED_TIMESTAMP)
            return PROBE_STATUS_TIMESTAMP_MISMATCH;

        if (nt->OptionalHeader.SizeOfImage != EXPECTED_SIZE_OF_IMAGE)
            return PROBE_STATUS_IMAGE_SIZE_MISMATCH;

        return PROBE_STATUS_MATCH;
    }
    __except (EXCEPTION_EXECUTE_HANDLER)
    {
        return PROBE_STATUS_MALFORMED_PE;
    }
}

void LogStatus(ProbeStatus status)
{
    char message[256];
    const char* detail = "unknown";

    switch (status)
    {
    case PROBE_STATUS_MATCH:
        detail = "MATCH";
        break;
    case PROBE_STATUS_NOT_PE32:
        detail = "NOT_PE32";
        break;
    case PROBE_STATUS_TIMESTAMP_MISMATCH:
        detail = "TIMESTAMP_MISMATCH";
        break;
    case PROBE_STATUS_IMAGE_SIZE_MISMATCH:
        detail = "SIZE_OF_IMAGE_MISMATCH";
        break;
    case PROBE_STATUS_HOST_UNAVAILABLE:
        detail = "HOST_UNAVAILABLE";
        break;
    case PROBE_STATUS_MALFORMED_PE:
        detail = "MALFORMED_PE";
        break;
    }

    _snprintf(message, sizeof(message),
        "[PeggleAimProbe] %s; expected PE32 timestamp=0x469B8AA5 SizeOfImage=0x2F1000",
        detail);
    message[sizeof(message) - 1] = '\0';
    OutputDebugStringA(message);
}

} // namespace

extern "C" __declspec(dllexport) unsigned int ProbeVerifyHostBuild()
{
    gStatus = VerifyHostBuild();
    LogStatus(gStatus);
    return static_cast<unsigned int>(gStatus);
}

extern "C" __declspec(dllexport) unsigned int ProbeGetStatus()
{
    return static_cast<unsigned int>(gStatus);
}

BOOL WINAPI DllMain(HINSTANCE, DWORD reason, LPVOID)
{
    if (reason == DLL_PROCESS_ATTACH)
    {
        gStatus = VerifyHostBuild();
        LogStatus(gStatus);
    }
    return TRUE;
}
