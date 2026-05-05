#include <windows.h>
#include <setupapi.h>
#include <stdio.h>
#include <tchar.h>

#pragma comment(lib, "Setupapi.lib")

void PrintDeviceProperty(
    HDEVINFO deviceInfoSet,
    SP_DEVINFO_DATA* deviceInfoData,
    DWORD property,
    const TCHAR* propertyName
)
{
    TCHAR buffer[1024];
    DWORD requiredSize = 0;
    DWORD propertyType = 0;

    BOOL success = SetupDiGetDeviceRegistryProperty(
        deviceInfoSet,
        deviceInfoData,
        property,
        &propertyType,
        (PBYTE)buffer,
        sizeof(buffer),
        &requiredSize
    );

    if (success)
    {
        _tprintf(TEXT("%s: %s\n"), propertyName, buffer);
    }
    else
    {
        _tprintf(TEXT("%s: none\n"), propertyName);
    }
}

int _tmain()
{
    HDEVINFO deviceInfoSet;
    SP_DEVINFO_DATA deviceInfoData;

    deviceInfoSet = SetupDiGetClassDevs(
        NULL,
        NULL,
        NULL,
        DIGCF_PRESENT | DIGCF_ALLCLASSES
    );

    if (deviceInfoSet == INVALID_HANDLE_VALUE)
    {
        printf("Couldn't get device list.\n");
        return 1;
    }

    deviceInfoData.cbSize = sizeof(SP_DEVINFO_DATA);

    if (!SetupDiEnumDeviceInfo(deviceInfoSet, 0, &deviceInfoData))
    {
        printf("No device found.\n");
        SetupDiDestroyDeviceInfoList(deviceInfoSet);
        return 1;
    }

    printf("Metaparameters:\n\n");

    PrintDeviceProperty(
        deviceInfoSet,
        &deviceInfoData,
        SPDRP_DEVICEDESC,
        TEXT("Description")
    );

    PrintDeviceProperty(
        deviceInfoSet,
        &deviceInfoData,
        SPDRP_FRIENDLYNAME,
        TEXT("Name")
    );

    PrintDeviceProperty(
        deviceInfoSet,
        &deviceInfoData,
        SPDRP_MFG,
        TEXT("Producer")
    );

    PrintDeviceProperty(
        deviceInfoSet,
        &deviceInfoData,
        SPDRP_CLASS,
        TEXT("Class")
    );

    PrintDeviceProperty(
        deviceInfoSet,
        &deviceInfoData,
        SPDRP_CLASSGUID,
        TEXT("Class GUID")
    );

    PrintDeviceProperty(
        deviceInfoSet,
        &deviceInfoData,
        SPDRP_HARDWAREID,
        TEXT("Hardware ID")
    );

    PrintDeviceProperty(
        deviceInfoSet,
        &deviceInfoData,
        SPDRP_SERVICE,
        TEXT("Service/driver")
    );

    SetupDiDestroyDeviceInfoList(deviceInfoSet);

    return 0;
}