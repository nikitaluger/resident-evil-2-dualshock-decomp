/* identical to installFirstfileHook in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_80095C2C(s8 *deviceName, s32 dirEntry);
s32 func_800987FC(s8 *arg0, s8 *arg1);
s32 func_80095B28(void);
extern s8 D_800C4038;
extern s32 D_800C4030;

/* One entry of the BIOS device table: driver name, then the driver vector with
   dt_firstfile at +0x34. */
typedef struct DeviceTable {
    s8 *dt_string;
    u8 pad_4[0x30];
    void *dt_firstfile;
    u8 pad_38[0x18];
} DeviceTable;

#define DeviceTablePtr (*(DeviceTable **)0x150)
#define DeviceTableSize (*(u32 *)0x154)

/**
 * Installs a temporary hook on a device's firstfile entry: copies the device
 * name from deviceName into D_800C4038, finds the matching device table
 * entry, saves its dt_firstfile handler and points it at func_80095B28 (which
 * restores and calls the original), then performs the firstfile call.
 */
s32 func_8009598C(s8 *deviceName, s32 dirEntry) {
    s8 *src;
    s8 *nameDst;
    DeviceTable *devTab;
    DeviceTable *loopEnd;
    DeviceTable *devTabEnd;
    u32 devTabSize;
    s32 found;

    src = deviceName;
    nameDst = ((s8 *)&D_800C4038);
    if (*src >= 0x3B) {
        do {
            *nameDst = *src;
            src++;
            nameDst++;
        } while (*src >= 0x3B);
    }
    *nameDst = 0;
    devTab = DeviceTablePtr;
    devTabSize = DeviceTableSize;
    devTabEnd = devTab + devTabSize / sizeof(DeviceTable);
    if (devTab < devTabEnd) {
        loopEnd = devTabEnd;
        do {
            if (devTab->dt_string != NULL && func_800987FC(devTab->dt_string, (s8 *)(dev_hi95b() + 0x4080)) == 0) {
                D_800C4030 = (s32)devTab->dt_firstfile;
                found = 1;
                goto check_found;
            }
            devTab++;
        } while (devTab < loopEnd);
    }
    found = 0;
check_found:
    if (found == 0) {
        return 0;
    }
    devTab = DeviceTablePtr;
    devTabSize = DeviceTableSize;
    devTabEnd = devTab + devTabSize / sizeof(DeviceTable);
    if (devTab < devTabEnd) {
        empty_barrier();
        loopEnd = devTabEnd;
        do {
            if (devTab->dt_string != NULL && func_800987FC(devTab->dt_string, (s8 *)(dev_hi95b() + 0x4080)) == 0) {
                devTab->dt_firstfile = (void *)func_80095B28;
                break;
            }
            devTab++;
        } while (devTab < loopEnd);
    }
    return func_80095C2C(deviceName, dirEntry);
}
