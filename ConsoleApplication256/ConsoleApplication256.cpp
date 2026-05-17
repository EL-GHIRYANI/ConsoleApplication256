#include <iostream>
#include <windows.h>

int main()
{
    STARTUPINFO si;
    PROCESS_INFORMATION pi;

    ZeroMemory(&si, sizeof(si));
    si.cb = sizeof(si);
    ZeroMemory(&pi, sizeof(pi));

    // استدعاء البرنامج باسمه مباشرة ليجده الويندوز تلقائياً
    wchar_t path[] = L"mspaint.exe";

    if (!CreateProcess(
        NULL,
        path,
        NULL,
        NULL,
        FALSE,
        0,
        NULL,
        NULL,
        &si,
        &pi
    ))
    {
        std::cout << "Create Process Failed. Error code: " << GetLastError() << std::endl;
        return -1;
    }

    // الانتظار حتى تغلق الرسام
    WaitForSingleObject(pi.hProcess, INFINITE);

    std::cout << "Child Complete" << std::endl;

    CloseHandle(pi.hProcess);
    CloseHandle(pi.hThread);

    return 0;
}