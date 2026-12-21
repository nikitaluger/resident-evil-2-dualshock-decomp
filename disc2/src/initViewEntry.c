/* identical to func_80034918 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern void *gRoomWork;
extern void *gMotionWork;
extern s16 gViewIndex;

/**
 * Initialises the current view entry (selected by gViewIndex) in the room's view array: sets its
 * colour/alpha bytes to 0x80, builds a flat 3x3 rotation matrix (0x78 on the diagonal, zero
 * elsewhere), sets the draw distance to 0xFA0 and the position from the motion work, and clears byte
 * 1.
 */
/* Initialises one 0x28-byte door-clear view entry for the current view index: sets colour bytes, clears a 2x3 block, and copies position/scale values from the motion-work entry. */ void initViewEntry(void) {
    s16 row;
    s16 col;
    u8 *view;
    u8 *motion;
    s32 unused;

    motion = (u8 *)((*(s32 *)((u8 *)gMotionWork + 0x198)) + 0x5A8);
    view = (u8 *)((*(s32 *)((u8 *)gRoomWork + 0x2C)) + (gViewIndex * 0x28));

    view[0xF] = 0x80;
    view[0xE] = 0x80;
    view[0xD] = 0x80;

    for (row = 1; row < 3; row++) {
        for (col = 0; col < 3; col++) {
            u8 *r = (u8 *)((row * 3) + (s32)view + 4);
            r[col] = 0;
        }
    }

    view[4] = 0x78;
    view[5] = 0x78;
    view[6] = 0x78;
    *(s16 *)(view + 0x22) = 0xFA0;
    view[1] = 0;
    *(s16 *)(view + 0x10) = *(s32 *)(motion + 0x14);
    *(s16 *)(view + 0x12) = *(s32 *)(motion + 0x18) - 0x190;
    *(s16 *)(view + 0x14) = *(s32 *)(motion + 0x14);
}
