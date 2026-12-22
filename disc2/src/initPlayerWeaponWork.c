/* identical to func_8002E4F8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 gWeaponTmdBuffer;
extern s32 gWeaponPartTmd;
extern s32 gWeaponTmd2;
extern s32 gWeaponPacketBuffer;
extern s32 gWeaponPartPacket;
extern s32 gWeaponPartPacket2;

/* Player work prefix: the parts work block is reached through the pointer at +0x1A4. */
typedef struct {
    char pad0[0x1A4];
    void *pPartsWork;
} PlayerWorkHead;

/* Tail of the parts work block: the player's weapon part model pointers, kept
 * there across model rebuilds. */
typedef struct {
    char pad0[0x76C];
    s32 tmd;      /* 0x76C: weapon part TMD */
    s32 packet;   /* 0x770: weapon part GPU packet */
    s32 tmd2;     /* 0x774: weapon part TMD 2 */
    s32 packet2;  /* 0x778: weapon part GPU packet 2 */
} PartsWorkTail;

/**
 * Reserves the player weapon work area out of memTop: 0x3000 bytes for the weapon
 * TMD and 0x2200 bytes for its GPU packets, recording both in gWeaponTmdBuffer and
 * gWeaponPacketBuffer. It also copies the weapon part model pointers out of the
 * player's parts work block into their globals, and returns the first free byte.
 */
s32 initPlayerWeaponWork(void *player, s32 memTop) {
    PartsWorkTail *parts;

    parts = ((PlayerWorkHead *) player)->pPartsWork;
    gWeaponTmdBuffer = memTop;
    memTop += 0x3000;
    gWeaponPacketBuffer = memTop;
    gWeaponPartTmd = parts->tmd;
    gWeaponPartPacket = parts->packet;
    gWeaponTmd2 = parts->tmd2;
    gWeaponPartPacket2 = parts->packet2;
    return memTop + 0x2200;
}
