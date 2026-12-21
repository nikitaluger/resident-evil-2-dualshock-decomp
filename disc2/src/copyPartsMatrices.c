/**
 * Copies seven 32-byte MATRIX records between slots of the object's part array
 * (the pointer at work+0x198), pairing source parts with display parts exactly
 * as the part table does: 8->17, 12->18, 13->15, 14->19, 9->20, 10->21, 11->22.
 * Each part record is 0xAC bytes and keeps its matrix at +0x18.
 */
void copyPartsMatrices(void *work) {
    u8 *obj = (u8 *)work;
    s32 *parts;
    s32 m0, m1, m2, m3;

    /* part 8 -> part 17 */
    parts = *(s32 **)(obj + 0x198);
    m0 = parts[0x578/4]; m1 = parts[0x57C/4]; m2 = parts[0x580/4]; m3 = parts[0x584/4];
    parts[0xB84/4] = m0; parts[0xB88/4] = m1; parts[0xB8C/4] = m2; parts[0xB90/4] = m3;
    { s32 *forcedPtr; do { forcedPtr = parts; } while (0); parts = forcedPtr; }
    m0 = parts[0x588/4]; m1 = parts[0x58C/4]; m2 = parts[0x590/4]; m3 = parts[0x594/4];
    parts[0xB94/4] = m0; parts[0xB98/4] = m1; parts[0xB9C/4] = m2; parts[0xBA0/4] = m3;

    /* part 12 -> part 18 */
    parts = *(s32 **)(obj + 0x198);
    m0 = parts[0x828/4]; m1 = parts[0x82C/4]; m2 = parts[0x830/4]; m3 = parts[0x834/4];
    parts[0xC30/4] = m0; parts[0xC34/4] = m1; parts[0xC38/4] = m2; parts[0xC3C/4] = m3;
    { s32 *forcedPtr; do { forcedPtr = parts; } while (0); parts = forcedPtr; }
    m0 = parts[0x838/4]; m1 = parts[0x83C/4]; m2 = parts[0x840/4]; m3 = parts[0x844/4];
    parts[0xC40/4] = m0; parts[0xC44/4] = m1; parts[0xC48/4] = m2; parts[0xC4C/4] = m3;

    /* part 13 -> part 15 */
    parts = *(s32 **)(obj + 0x198);
    m0 = parts[0x8D4/4]; m1 = parts[0x8D8/4]; m2 = parts[0x8DC/4]; m3 = parts[0x8E0/4];
    parts[0xA2C/4] = m0; parts[0xA30/4] = m1; parts[0xA34/4] = m2; parts[0xA38/4] = m3;
    { s32 *forcedPtr; do { forcedPtr = parts; } while (0); parts = forcedPtr; }
    m0 = parts[0x8E4/4]; m1 = parts[0x8E8/4]; m2 = parts[0x8EC/4]; m3 = parts[0x8F0/4];
    parts[0xA3C/4] = m0; parts[0xA40/4] = m1; parts[0xA44/4] = m2; parts[0xA48/4] = m3;

    /* part 14 -> part 19 */
    parts = *(s32 **)(obj + 0x198);
    m0 = parts[0x980/4]; m1 = parts[0x984/4]; m2 = parts[0x988/4]; m3 = parts[0x98C/4];
    parts[0xCDC/4] = m0; parts[0xCE0/4] = m1; parts[0xCE4/4] = m2; parts[0xCE8/4] = m3;
    { s32 *forcedPtr; do { forcedPtr = parts; } while (0); parts = forcedPtr; }
    m0 = parts[0x990/4]; m1 = parts[0x994/4]; m2 = parts[0x998/4]; m3 = parts[0x99C/4];
    parts[0xCEC/4] = m0; parts[0xCF0/4] = m1; parts[0xCF4/4] = m2; parts[0xCF8/4] = m3;

    /* part 9 -> part 20 */
    parts = *(s32 **)(obj + 0x198);
    m0 = parts[0x624/4]; m1 = parts[0x628/4]; m2 = parts[0x62C/4]; m3 = parts[0x630/4];
    parts[0xD88/4] = m0; parts[0xD8C/4] = m1; parts[0xD90/4] = m2; parts[0xD94/4] = m3;
    { s32 *forcedPtr; do { forcedPtr = parts; } while (0); parts = forcedPtr; }
    m0 = parts[0x634/4]; m1 = parts[0x638/4]; m2 = parts[0x63C/4]; m3 = parts[0x640/4];
    parts[0xD98/4] = m0; parts[0xD9C/4] = m1; parts[0xDA0/4] = m2; parts[0xDA4/4] = m3;

    /* part 10 -> part 21 */
    parts = *(s32 **)(obj + 0x198);
    m0 = parts[0x6D0/4]; m1 = parts[0x6D4/4]; m2 = parts[0x6D8/4]; m3 = parts[0x6DC/4];
    parts[0xE34/4] = m0; parts[0xE38/4] = m1; parts[0xE3C/4] = m2; parts[0xE40/4] = m3;
    { s32 *forcedPtr; do { forcedPtr = parts; } while (0); parts = forcedPtr; }
    m0 = parts[0x6E0/4]; m1 = parts[0x6E4/4]; m2 = parts[0x6E8/4]; m3 = parts[0x6EC/4];
    parts[0xE44/4] = m0; parts[0xE48/4] = m1; parts[0xE4C/4] = m2; parts[0xE50/4] = m3;

    /* part 11 -> part 22 (last word written volatile) */
    { s32 n0, n1, n2, n3;
    parts = *(s32 **)(obj + 0x198);
    n0 = parts[0x77C/4]; n1 = parts[0x780/4]; n2 = parts[0x784/4]; n3 = parts[0x788/4];
    parts[0xEE0/4] = n0; parts[0xEE4/4] = n1; parts[0xEE8/4] = n2; parts[0xEEC/4] = n3;
    { s32 *forcedPtr; do { forcedPtr = parts; } while (0); parts = forcedPtr; }
    n0 = parts[0x78C/4]; n1 = parts[0x790/4]; n2 = parts[0x794/4]; n3 = parts[0x798/4];
    parts[0xEF0/4] = n0; parts[0xEF4/4] = n1; parts[0xEF8/4] = n2; ((volatile s32 *)parts)[0xEFC/4] = n3;
    }
}
