#include <windows.h>
#include <stdio.h>
#include <tchar.h>

#define MAX_VALUE_NAME 16383

void EnumerateValues(HKEY hKey)
{
    DWORD cValues = 0;
    DWORD retCode = 0;

    retCode = RegQueryInfoKey(
        hKey,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        NULL,
        &cValues,
        NULL,
        NULL,
        NULL,
        NULL
    );

    if (retCode != ERROR_SUCCESS)
    {
        printf("RegQueryInfoKey failed.\n");
        return;
    }

    printf("Number of values: %lu\n\n", cValues);

    TCHAR valueName[MAX_VALUE_NAME];
    DWORD valueNameSize;

    for (DWORD i = 0; i < cValues; i++)
    {
        valueNameSize = MAX_VALUE_NAME;
        valueName[0] = '\0';

        retCode = RegEnumValue(
            hKey,
            i,
            valueName,
            &valueNameSize,
            NULL,
            NULL,
            NULL,
            NULL
        );

        if (retCode == ERROR_SUCCESS)
        {
            _tprintf(TEXT("Value %lu: %s\n"), i + 1, valueName);
        }
    }
}

int _tmain()
{
    HKEY hKey = NULL;

    LONG status = RegOpenKeyEx(
        HKEY_CURRENT_USER,
        TEXT("Software\\Microsoft\\Windows\\CurrentVersion\\Explorer"),
        0,
        KEY_READ,
        &hKey
    );

    if (status != ERROR_SUCCESS)
    {
        printf("Could not open registry key.\n");
        return 1;
    }

    EnumerateValues(hKey);

    RegCloseKey(hKey);

    return 0;
}