u16 func_8005075C(s32 X, s32 Z, s32 Sx, s32 Sz, s32 Sw, s32 Sd, s32 *pX, s32 *pZ) {
    s32 Slope;
    s32 Dir;

    Slope = Sd * (X - Sx) / Sw;
    Dir = 0;
    if (Slope < Z - Sz) {
        Dir = 2;
        if (-Slope < Z - (Sz + Sd)) {
            Dir = 3;
        }
    } else if (-Slope > Z - (Sz + Sd)) {
        Dir = 1;
    }
    switch (Dir) {
    case 0:
        *pX = Sx + Sw;
        break;
    case 1:
        *pZ = Sz;
        break;
    case 2:
        *pX = Sx;
        break;
    case 3:
        *pZ = Sz + Sd;
        break;
    }
}
