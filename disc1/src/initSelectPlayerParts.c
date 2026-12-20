/* Player work (ENEMY_WORK) fields used here: the first attack/collision box
 * entry at 0x84 and the parts array pointer at 0x198. */
typedef struct {
    char pad0[0x90];
    s16 atdW;    /* 0x90: Atd[0].W */
    s16 atdD;    /* 0x92: Atd[0].D */
    char pad94[0x4];
    s16 atdOfsY; /* 0x98: Atd[0].Ofs_y */
    s16 atdAtW;  /* 0x9A: Atd[0].At_w */
    s16 atdAtD;  /* 0x9C: Atd[0].At_d */
    s16 atdAtH;  /* 0x9E: Atd[0].At_h */
    char padA0[0xF8];
    void *pSinParts; /* 0x198: PARTS_W array */
} SelectPlayerWork;

/* Fields of the PARTS_W array at player work +0x198 that this routine writes.
 * Parts are 0xAC bytes each, so the fields of part N sit at N * 0xAC + the
 * PARTS_W member offset (Be_flg 0x00, Pos 0x2C, Cdir_y 0x6A, Free 0x98,
 * pSuper 0x74, Timer3 0x86, pOya_parts 0x94). Members are listed in address
 * order and named after the part they belong to. */
typedef struct {
    char pad000[0xA14];
    s32 p15BeFlg;      /* 0xA14 */
    char padA18[0x28];
    s32 p15PosX;       /* 0xA40 */
    s32 p15PosY;       /* 0xA44 */
    s32 p15PosZ;       /* 0xA48 */
    char padA4C[0x32];
    s16 p15CdirY;      /* 0xA7E */
    char padA80[0x2C];
    s16 p15Free0;      /* 0xAAC */
    s16 p15Free1;      /* 0xAAE */
    char padAB0[0x10];
    s32 p16BeFlg;      /* 0xAC0 */
    char padAC4[0x28];
    s32 p16PosX;       /* 0xAEC */
    s32 p16PosY;       /* 0xAF0 */
    s32 p16PosZ;       /* 0xAF4 */
    char padAF8[0x32];
    s16 p16CdirY;      /* 0xB2A */
    char padB2C[0x2C];
    s16 p16Free0;      /* 0xB58 */
    s16 p16Free1;      /* 0xB5A */
    char padB5C[0x10];
    s32 p17BeFlg;      /* 0xB6C */
    char padB70[0x28];
    s32 p17PosX;       /* 0xB98 */
    s32 p17PosY;       /* 0xB9C */
    s32 p17PosZ;       /* 0xBA0 */
    char padBA4[0x32];
    s16 p17CdirY;      /* 0xBD6 */
    char padBD8[0x2C];
    s16 p17Free0;      /* 0xC04 */
    s16 p17Free1;      /* 0xC06 */
    char padC08[0x10];
    s32 p18BeFlg;      /* 0xC18 */
    char padC1C[0x28];
    s32 p18PosX;       /* 0xC44 */
    s32 p18PosY;       /* 0xC48 */
    s32 p18PosZ;       /* 0xC4C */
    char padC50[0x32];
    s16 p18CdirY;      /* 0xC82 */
    char padC84[0x2C];
    s16 p18Free0;      /* 0xCB0 */
    s16 p18Free1;      /* 0xCB2 */
    char padCB4[0x10];
    s32 p19BeFlg;      /* 0xCC4 */
    char padCC8[0x28];
    s32 p19PosX;       /* 0xCF0 */
    s32 p19PosY;       /* 0xCF4 */
    s32 p19PosZ;       /* 0xCF8 */
    char padCFC[0x3C];
    void *p19Super;    /* 0xD38 */
    char padD3C[0xE];
    s16 p19Timer3;     /* 0xD4A */
    char padD4C[0xC];
    void *p19OyaParts; /* 0xD58 */
} SelectPartsWork;

/**
 * Initializes the five hand-attached parts (slots 15-19) of one Extreme Battle
 * character-select player: sets the player's collision/attack box extents,
 * seeds each part's offset, angle and free work, marks the parts present, and
 * links the last part to the hand matrix (part 11) and to the root position.
 */
void initSelectPlayerParts(void *arg0) {
    void *rootPos;
    void *parts;

    (((SelectPlayerWork *) arg0)->atdAtW) = 0x15E;
    (((SelectPlayerWork *) arg0)->atdAtD) = 0x15E;
    (((SelectPlayerWork *) arg0)->atdW) = 0x15E;
    parts = (((SelectPlayerWork *) arg0)->pSinParts);
    (((SelectPlayerWork *) arg0)->atdOfsY) = -0x546;
    (((SelectPlayerWork *) arg0)->atdD) = 0x15E;
    (((SelectPlayerWork *) arg0)->atdAtH) = 0x546;
    (((SelectPartsWork *) parts)->p15PosX) = -0x28;
    (((SelectPartsWork *) parts)->p15PosY) = -0x170;
    (((SelectPartsWork *) parts)->p16PosX) = -0x30;
    (((SelectPartsWork *) parts)->p16PosY) = -0x20;
    (((SelectPartsWork *) parts)->p17PosX) = -0x5B;
    (((SelectPartsWork *) parts)->p15PosZ) = 0;
    (((SelectPartsWork *) parts)->p15Free0) = 0;
    (((SelectPartsWork *) parts)->p15Free1) = 0;
    (((SelectPartsWork *) parts)->p15CdirY) = 0;
    (((SelectPartsWork *) parts)->p16PosZ) = 0;
    (((SelectPartsWork *) parts)->p16Free0) = 0;
    (((SelectPartsWork *) parts)->p16Free1) = 0;
    (((SelectPartsWork *) parts)->p16CdirY) = 0;
    (((SelectPartsWork *) parts)->p17PosY) = 0x61;
    (((SelectPartsWork *) parts)->p17PosZ) = 0;
    (((SelectPartsWork *) parts)->p17Free0) = 0;
    (((SelectPartsWork *) parts)->p17Free1) = 0;
    (((SelectPartsWork *) parts)->p17CdirY) = 0;
    (((SelectPartsWork *) parts)->p18PosX) = -1;
    (((SelectPartsWork *) parts)->p18PosY) = 0x7F;
    (((SelectPartsWork *) parts)->p15BeFlg) |= 0x41;
    (((SelectPartsWork *) parts)->p16BeFlg) |= 0x41;
    (((SelectPartsWork *) parts)->p17BeFlg) |= 0x41;
    (((SelectPartsWork *) parts)->p18PosZ) = 0;
    (((SelectPartsWork *) parts)->p18Free0) = 0;
    (((SelectPartsWork *) parts)->p18Free1) = 0;
    (((SelectPartsWork *) parts)->p18CdirY) = 0;
    (((SelectPartsWork *) parts)->p19BeFlg) = 1;
    (((SelectPartsWork *) parts)->p18BeFlg) |= 0x41;
    (((SelectPartsWork *) parts)->p19Super) = (((SelectPlayerWork *) arg0)->pSinParts) + 0x7AC;
    rootPos = (((SelectPlayerWork *) arg0)->pSinParts) + 0x2C;
    (((SelectPartsWork *) parts)->p19PosX) = 0x40;
    (((SelectPartsWork *) parts)->p19PosZ) = 0;
    (((SelectPartsWork *) parts)->p19PosY) = 0x3C0;
    (((SelectPartsWork *) parts)->p19Timer3) = 0xFF;
    (((SelectPartsWork *) parts)->p19OyaParts) = rootPos;
}
