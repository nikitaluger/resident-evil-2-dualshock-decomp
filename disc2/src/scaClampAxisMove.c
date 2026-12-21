/* identical to func_8004FA28 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/**
 * Compute how far an actor can move along one axis before hitting an SCA
 * collision rectangle, clamped by the frame's movement amount and floored at
 * zero.  The axis and direction come from bits 4-5 of the rectangle's type
 * word.  Called by scaCheckCollision.
 */
s32 scaClampAxisMove(u8 *pos, s32 cur, s32 prev, u8 *rect) {
    s32 dist;
    s32 move;
    s32 mode;

    mode = (*(u16 *)(rect + 0xA) & 0x30) >> 4;
    switch (mode) {
    case 0:
        dist = ((*(s16 *)rect + *(u16 *)(rect + 4) - *(s32 *)pos) / 540) * 450;
        break;
    case 1:
        dist = (*(s32 *)pos - *(s16 *)rect) / 540 * 450;
        break;
    case 2:
        dist = ((*(s16 *)(rect + 2) + *(u16 *)(rect + 6) - *(s32 *)(pos + 8)) / 540) * 450;
        break;
    case 3:
        dist = (*(s32 *)(pos + 8) - *(s16 *)(rect + 2)) / 540 * 450;
        break;
    }
    move = cur - prev;
    if (move < dist) {
        dist = move;
    }
    if (dist < 0) {
        dist = 0;
    }
    return dist;
}
