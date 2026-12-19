/* identical to func_80087F00 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_80085E58(s32 arg0);
s32 func_800987D4(char *);
s32 func_8009884C(char *, ...);
s32 func_80085E58(s32);
s32 func_80086190(void);
void func_8008835C(void);
s32 func_800873E4(void);
s32 func_8008796C(s32, char *);

typedef struct {
    s32 unk0;
    s32 unk4;
} Result_t;

typedef struct {
    s32 unk0;
    s32 unk4;
    char *unk8;
} Alarm_t;

typedef struct {
    u8 sync;
    u8 ready;
    u8 c;
} Intr_t;

extern char D_80012100[];
extern char D_80012110[];
extern char D_8001219C[];
extern char D_800121A4[];
extern char D_800121B4[];
extern void (*D_800ACDA8)(u8, u8 *);
extern void (*D_800ACDAC)(u8, u8 *);
extern s32 D_800ACDB4;
extern u8 D_800ACDC8;
extern u8 D_800ACDC9;
extern s32 D_800ACDC4[];
extern s32 D_800ACDD0[];
extern s32 D_800ACE50[];
extern s32 D_800ACEF0[];
extern volatile u8 *D_800AD070;
extern volatile u8 *D_800AD074;
extern volatile u8 *D_800AD078;
extern volatile Intr_t D_800AD088[];
extern Result_t D_800C3CF8[3];
extern Alarm_t D_800C3D10;

static __inline__ void rescpy(void *_dst, void *_src, u32 _size) {
    char *pDst = (char *)_dst;
    char *pSrc = (char *)_src;

    if (pDst == 0) {
        return;
    }

    while (_size--) {
        *pDst++ = *pSrc++;
    }
}

static __inline__ void set_alarm(char *name) {
    ((Alarm_t *)&D_800C3D10)->unk0 = func_80085E58(-1) + 0x3C0;
    ((Alarm_t *)&D_800C3D10)->unk4 = 0;
    ((Alarm_t *)&D_800C3D10)->unk8 = name;
}

static __inline__ s32 get_alarm(void) {
    if (((Alarm_t *)&D_800C3D10)->unk0 < func_80085E58(-1) ||
        ((Alarm_t *)&D_800C3D10)->unk4++ > 0x3C0000) {
        func_800987D4(D_80012100);
        func_8009884C(D_80012110, ((Alarm_t *)&D_800C3D10)->unk8,
                      D_800ACDD0[D_800ACDC9], D_800ACE50[D_800AD088[0].sync],
                      D_800ACE50[D_800AD088[0].ready]);
        func_8008835C();
        return -1;
    } else {
        return 0;
    }
}

static __inline__ void callback(void) {
    u8 masked;
    s32 status;

    masked = *D_800AD070 & 0x3;
    while ((status = func_800873E4())) {
        if ((status & 0x4) != 0 && D_800ACDAC) {
            D_800ACDAC(D_800AD088[0].ready, (u8 *)&D_800C3CF8[1]);
        }
        if ((status & 0x2) != 0 && D_800ACDA8) {
            D_800ACDA8(D_800AD088[0].sync, (u8 *)&D_800C3CF8[0]);
        }
    }
    *D_800AD070 = masked;
}

s32 func_80087EB8(u8 arg0, u8 *arg1, u8 *arg2, s32 arg3) {
    s32 i;

    if (!(D_800ACDB4 < 2)) {
        func_8009884C(D_8001219C, D_800ACDD0[arg0]);
    }

    if ((D_800ACEF0[0x40 + arg0] != 0) && (arg1 == 0)) {
        if (D_800ACDB4 > 0) {
            func_8009884C(D_800121A4, D_800ACDD0[arg0]);
        }
        return -2;
    }

    func_8008796C(0, 0);

    if (arg0 == 2) {
        for (i = 0; i < 0x4; ++i) {
            *(u8 *)((u32)&D_800ACDC4 + i) = arg1[i];
        }
    }

    if (arg0 == 0xE) {
        D_800ACDC8 = *arg1;
    }

    D_800AD088[0].sync = 0;
    if (D_800ACEF0[arg0] != 0) {
        D_800AD088[0].ready = 0;
    }

    *D_800AD070 = 0;
    for (i = 0; i < D_800ACEF0[0x40 + arg0]; ++i) {
        *D_800AD078 = arg1[i];
    }
    D_800ACDC9 = arg0;
    *D_800AD074 = D_800ACDC9;

    if (arg3 != 0) {
        return 0;
    }

    set_alarm(D_800121B4);

    while (D_800AD088[0].sync == 0) {
        if (get_alarm() != 0) {
            return -1;
        }

        if (func_80086190() != 0) {
            callback();
        }
    }

    rescpy(arg2, &D_800C3CF8[0], sizeof(Result_t));
    return -!(D_800AD088[0].sync ^ 0x5);
}
