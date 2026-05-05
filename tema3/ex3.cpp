#include <windows.h>
#include <tchar.h>
#include <stdio.h>

#define SERVICE_NAME TEXT("HelloWorldService")

SERVICE_STATUS g_ServiceStatus;
SERVICE_STATUS_HANDLE g_StatusHandle = NULL;

void LogEventViewerMessage()
{
    HANDLE hEventLog = RegisterEventSource(
        NULL,
        SERVICE_NAME
    );

    if (hEventLog == NULL)
        return;

    LPCTSTR messages[1];
    messages[0] = TEXT("Hello World! Serviciul a fost initializat.");

    ReportEvent(
        hEventLog,              // handle event log
        EVENTLOG_INFORMATION_TYPE,
        0,                      // category
        1000,                   // event ID
        NULL,                   // user SID
        1,                      // number of strings
        0,                      // raw data size
        messages,               // strings
        NULL                    // raw data
    );

    DeregisterEventSource(hEventLog);
}

void SetServiceState(DWORD state, DWORD exitCode, DWORD waitHint)
{
    g_ServiceStatus.dwServiceType = SERVICE_WIN32_OWN_PROCESS;
    g_ServiceStatus.dwCurrentState = state;
    g_ServiceStatus.dwWin32ExitCode = exitCode;
    g_ServiceStatus.dwWaitHint = waitHint;
    g_ServiceStatus.dwCheckPoint = 0;

    if (state == SERVICE_START_PENDING)
        g_ServiceStatus.dwControlsAccepted = 0;
    else
        g_ServiceStatus.dwControlsAccepted = SERVICE_ACCEPT_STOP;

    SetServiceStatus(g_StatusHandle, &g_ServiceStatus);
}

void WINAPI ServiceCtrlHandler(DWORD controlCode)
{
    switch (controlCode)
    {
    case SERVICE_CONTROL_STOP:
        SetServiceState(SERVICE_STOPPED, NO_ERROR, 0);
        break;

    default:
        SetServiceStatus(g_StatusHandle, &g_ServiceStatus);
        break;
    }
}

void WINAPI ServiceMain(DWORD argc, LPTSTR* argv)
{
    g_StatusHandle = RegisterServiceCtrlHandler(
        SERVICE_NAME,
        ServiceCtrlHandler
    );

    if (g_StatusHandle == NULL)
        return;

    SetServiceState(SERVICE_START_PENDING, NO_ERROR, 3000);

    LogEventViewerMessage();

    SetServiceState(SERVICE_RUNNING, NO_ERROR, 0);

    SetServiceState(SERVICE_STOPPED, NO_ERROR, 0);
}

int _tmain(int argc, TCHAR* argv[])
{
    SERVICE_TABLE_ENTRY serviceTable[] =
    {
        { (LPTSTR)SERVICE_NAME, ServiceMain },
        { NULL, NULL }
    };

    return 0;
}