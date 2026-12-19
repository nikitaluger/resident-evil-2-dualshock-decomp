/* identical to func_800887B4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_80085E58(s32 arg0);
s32 func_800987D4(char *);
s32 func_8009884C(char *, ...);
s32 func_80085E58(s32);
s32 func_800861D8(void);
void func_8008835C(void);
s32 func_8008742C(void);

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
extern char D_80012208[];
extern void (*D_800ACDEC)(u8, u8 *);
extern void (*D_800ACDF0)(u8, u8 *);
extern u8 D_800ACDC9;
extern s32 D_800ACDD0[];
extern s32 D_800ACE50[];
extern volatile u8 *D_800AD0B4;
extern volatile Intr_t D_800AD088[];
extern Result_t D_800C3D40[3];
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

    masked = *D_800AD0B4 & 0x3;
    while ((status = func_8008742C())) {
        if ((status & 0x4) != 0 && D_800ACDF0) {
            D_800ACDF0(D_800AD088[0].ready, (u8 *)&D_800C3D40[1]);
        }
        if ((status & 0x2) != 0 && D_800ACDEC) {
            D_800ACDEC(D_800AD088[0].sync, (u8 *)&D_800C3D40[0]);
        }
    }
    *D_800AD0B4 = masked;
}

s32 func_8008876C(s32 arg0) {
    set_alarm(D_80012208);

    while (1) {
        if (get_alarm() != 0) {
            return -1;
        }

        if (*(*(volatile u32 * *) &D_800AD0B4) & 0x1000000) {
            if (arg0 != 0) {
                return 1;
            }
        } else {
            return 0;
        }
    }

    return 0;
}
