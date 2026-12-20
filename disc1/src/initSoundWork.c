/* machine draft (m2c) for gcc-2.7.2-psx -O2 -G8, tried by autopilot */
extern s8 Vab_id;
extern s8 D_800D4C49;
extern s8 D_800D4C4A;
extern s8 Vab_id_enemy;
extern s8 D_800D4C4C;
extern s8 D_800D4C4D;
extern s8 D_800D4C4E;
extern s32 D_800D4C78;
extern s16 D_800D4CD0;
extern char gSpuVoiceTable[];
extern s32 D_800D765C;
extern s16 D_800D783C;
extern s32 D_800D8CE4;
extern s8 D_800DBB70;
extern s32 pEdt_adr;
extern s32 D_800DBB7C;
extern s32 D_800DBB80;
extern s32 pEdt_adr_enemy;
extern s32 D_800DBB8C;
extern s32 D_800DCB9C;
extern s8 D_800DFADF;
extern s32 Snd_cd_on;

/**
 * Resets the sound system state before it is re-initialised: stops CD sound,
 * clears the VAB ids and the sound flags, installs the default stereo volume
 * values (0x7F007F max, 0x400040 mid) and zeroes the 0x300-byte SPU/sequence
 * work buffer at gSpuVoiceTable plus the 24 halfwords below D_800D4CD0. Finally it
 * points the two sequence-edit areas at their heap buffers.
 */
void initSoundWork(void) {
    s32 maxVolume, halfVolume;
    char *work;
    char *volume;
    char *clear0;
    char *clear1;
    char *clear2;
    char *clear3;
    char *clear4;
    char *clear5;
    char *clear6;
    char *clear7;
    s32 count;

    maxVolume = 0x7F007F;
    halfVolume = 0x400040;
    count = 0x18;
    work = gSpuVoiceTable;
    clear7 = work + 0x31C;
    clear6 = work + 0x318;
    clear5 = work + 0x314;
    clear4 = work + 0x310;
    clear3 = work + 0x30C;
    clear2 = work + 0x308;
    clear1 = work + 0x304;
    clear0 = work + 0x300;
    volume = (char *)&D_800D4CD0;
    {
        D_800DBB70 = 0;
        D_800DFADF = 0;
        D_800D783C = 0;
        Snd_cd_on = 0;
        D_800DCB9C = maxVolume;
        D_800D765C = halfVolume;
    }
    D_800D8CE4 = halfVolume;
    D_800D4C78 = maxVolume;
    Vab_id_enemy = -1;
    D_800D4C4A = -1;
    D_800D4C49 = -1;
    Vab_id = -1;
    D_800D4C4E = -1;
    D_800D4C4D = -1;
    D_800D4C4C = -1;
    do {
        clear7 -= 0x20;
        clear6 -= 0x20;
        clear5 -= 0x20;
        clear4 -= 0x20;
        clear3 -= 0x20;
        clear2 -= 0x20;
        clear1 -= 0x20;
        clear0 -= 0x20;
        volume -= 2;
        count -= 1;
        *(s16 *)volume = 0;
        *(s32 *)clear0 = 0;
        *(s32 *)clear1 = 0;
        *(s32 *)clear2 = 0;
        *(s32 *)clear3 = 0;
        *(s32 *)clear4 = 0;
        *(s32 *)clear5 = 0;
        *(s32 *)clear6 = 0;
        *(s32 *)clear7 = 0;
    } while (count != 0);
    pEdt_adr = 0x801FB700;
    D_800DBB7C = 0x801FAA00;
    D_800DBB8C = 0;
    pEdt_adr_enemy = 0;
    D_800DBB80 = 0;
}
