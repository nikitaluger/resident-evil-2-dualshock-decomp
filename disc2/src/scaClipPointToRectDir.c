/* identical to func_8005075C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* Given a point (X,Z) and a rectangle (Sx,Sz,Sw,Sd), figures which rectangle side the point falls against (0=none, 1=top, 2=left, 3=bottom) and writes the clamped boundary coordinate to *pX/*pZ. Used for SCA point-to-area clipping. */ u16 scaClipPointToRectDir(s32 pointX, s32 pointZ, s32 rectX, s32 rectZ, s32 rectW, s32 rectD, s32 *outX, s32 *outZ) {
    s32 slope;
    s32 side;

    slope = rectD * (pointX - rectX) / rectW;
    side = 0;
    if (slope < pointZ - rectZ) {
        side = 2;
        if (-slope < pointZ - (rectZ + rectD)) {
            side = 3;
        }
    } else if (-slope > pointZ - (rectZ + rectD)) {
        side = 1;
    }
    switch (side) {
    case 0:
        *outX = rectX + rectW;
        break;
    case 1:
        *outZ = rectZ;
        break;
    case 2:
        *outX = rectX;
        break;
    case 3:
        *outZ = rectZ + rectD;
        break;
    }
}
