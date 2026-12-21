extern void *gPlayerEm;

/**
 * Advances a swinging part's motion (the oracle's Parts_ryu): integrates the
 * signed byte aim deltas into the Free work area's Y/Z rotation words and counts
 * its aim timer down. When the timer reaches 0x8000 it snaps the part back to
 * rest, re-arms the blend timers, raises the be_flg bits that restart its draw,
 * and points it along the player's facing direction with a 90 degree Z tilt.
 */
void updateRyuPartMotion(PartsRyuView *part) {
    u16 timer;

    timer = part->free.swing.timer;
    if (timer & 0x7FFF) {
        part->free.swing.timer = timer - 1;
        part->free.swing.rotY += (s8)part->free.swing.addY;
        part->free.swing.rotZ += (s8)part->free.swing.addZ;
        if (*(u16 *)((u8 *)part + 0x9E) == 0x8000) {
            *(s16 *)((u8 *)part + 0x38) = 0;
            *(s16 *)((u8 *)part + 0x86) = 0;
            *(s16 *)((u8 *)part + 0x3C) = 0;
            *(s16 *)((u8 *)part + 0x3A) = 0;
            *(s8 *)((u8 *)part + 0x79) = 0x1E;
            *(s16 *)((u8 *)part + 0x3E) = 0;
            *(s32 *)part |= 0x1062;
            *(u16 *)((u8 *)part + 0x40) = *(u16 *)((u8 *)gPlayerEm + 0x76);
            *(s16 *)((u8 *)part + 0x42) = 0x400;
        }
    }
}
