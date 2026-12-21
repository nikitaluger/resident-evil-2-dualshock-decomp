/* Based on the matching installFirstfileHook in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library). */
s32 biosFirstfile(s8 *deviceName, s32 dirEntry);
s32 biosStrcmp(char *arg0, char *arg1);
s32 firstfileHook(void);
extern s8 deviceNameBuffer;
extern s32 savedFirstfileHandler;

#define DeviceTablePtr (*(BiosDeviceTable **)0x150)
#define DeviceTableSize (*(u32 *)0x154)

/**
 * Installs a temporary hook on the BIOS device table entry of the device named in
 * deviceName: it copies the name (up to the ':' separator) into deviceNameBuffer,
 * saves the entry's firstfile handler in savedFirstfileHandler and points the
 * entry at firstfileHook, which restores the handler and forwards the call.
 * Finally it runs the real firstfile(deviceName, dirEntry) call.
 */
s32 installFirstfileHook(s8 *deviceName, s32 dirEntry) {
    s8 *nameSrc;
    s8 *nameDst;
    BiosDeviceTable *device;
    BiosDeviceTable *scanEnd;
    BiosDeviceTable *deviceEnd;
    u32 tableBytes;
    s32 deviceFound;

    nameSrc = deviceName;
    nameDst = ((s8 *)&deviceNameBuffer);
    if (*nameSrc >= 0x3B) {
        do {
            *nameDst = *nameSrc;
            nameSrc++;
            nameDst++;
        } while (*nameSrc >= 0x3B);
    }
    *nameDst = 0;
    device = DeviceTablePtr;
    tableBytes = DeviceTableSize;
    deviceEnd = device + tableBytes / sizeof(BiosDeviceTable);
    if (device < deviceEnd) {
        scanEnd = deviceEnd;
        do {
            if (device->name != NULL && biosStrcmp(device->name, (char *)(dev_hi95b() + 0x4038)) == 0) {
                savedFirstfileHandler = (s32)device->firstfile;
                deviceFound = 1;
                goto check_found;
            }
            device++;
        } while (device < scanEnd);
    }
    deviceFound = 0;
check_found:
    if (deviceFound == 0) {
        return 0;
    }
    device = DeviceTablePtr;
    tableBytes = DeviceTableSize;
    deviceEnd = device + tableBytes / sizeof(BiosDeviceTable);
    if (device < deviceEnd) {
        empty_barrier();
        scanEnd = deviceEnd;
        do {
            if (device->name != NULL && biosStrcmp(device->name, (char *)(dev_hi95b() + 0x4038)) == 0) {
                device->firstfile = (void *)firstfileHook;
                break;
            }
            device++;
        } while (device < scanEnd);
    }
    return biosFirstfile(deviceName, dirEntry);
}
