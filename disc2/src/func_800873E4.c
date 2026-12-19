/* identical to func_8008742C in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_800987D4(char *);
s32 func_8009884C(char *, ...);

typedef struct {
    s32 unk0;
    s32 unk4;
} Result_t;

extern char D_8001212C[];
extern char D_80012138[];
extern char D_80012154[];
extern char D_80012168[];
extern s32 D_80012174[];
extern s32 D_800ACE70[];
extern s32 D_800ACDB4;
extern s32 D_800ACDB8;
extern s32 D_800ACDBC;
extern s32 D_800ACDC0;
extern u8 D_800ACDC9;
extern s32 D_800ACDD0[];
extern s32 D_800ACF70[];
extern volatile u8 D_800AD088[];
extern volatile u8 D_800AD089;
extern volatile u8 D_800AD08A;
extern volatile u8 *D_800AD070;
extern volatile u8 *D_800AD074;
extern volatile u8 *D_800AD078;
extern volatile u8 *D_800AD07C;
extern Result_t D_800C3CF8[3];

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

s32 func_800873E4(void) {
    volatile u8 nReg;
    u8 bHasError;
    s32 i;
    s32 j;

    volatile char buffer[8];

    *D_800AD070 = 1;

    nReg = *D_800AD07C & 0x7;

    if (nReg == 0) {
        return 0;
    }

    bHasError = 0;

    while (nReg != (*D_800AD07C & 7)) {
        nReg = *D_800AD07C & 0x7;
    }

    for (i = 0; i < 8; i++) {
        if ((*D_800AD070 & 0x20) == 0) {
            break;
        }
        buffer[i] = *D_800AD074;
    }

    for (j = i; j < 8; j++) {
        buffer[j] = 0;
    }

    *D_800AD070 = 1;

    *D_800AD07C = 0x7;

    *D_800AD078 = 0x7;

    if ((nReg != 3) || (D_800ACF70[D_800ACDC9] != 0)) {
        if ((D_800ACDB8 & 0x10) == 0 && (buffer[0] & 0x10) != 0) {
            D_800ACDC0++;
        }

        D_800ACDB8 = buffer[0];
        D_800ACDBC = buffer[1];

        bHasError = D_800ACDB8;
        bHasError &= (0x1 | 0x4 | 0x8 | 0x10);
    }

    if ((nReg == 5) && (0 < D_800ACDB4)) {
        func_8009884C(D_8001212C);
        if (D_800ACDB4 > 0) {
            func_8009884C(D_80012138, D_800ACDD0[D_800ACDC9], D_800ACDB8, D_800ACDBC);
        }
    }

    switch (nReg) {
    case 3:
        if (bHasError) {
            D_800AD088[0] = 5;
            rescpy(&D_800C3CF8[0], buffer, sizeof(Result_t));
            return 2;
        }

        if (D_800ACE70[D_800ACDC9] != 0) {
            D_800AD088[0] = 3;
            rescpy(&D_800C3CF8[0], buffer, sizeof(Result_t));
            return 1;
        }

        D_800AD088[0] = 2;
        rescpy(&D_800C3CF8[0], buffer, sizeof(Result_t));
        return 2;
    case 2:
        D_800AD088[0] = bHasError ? 5 : 2;
        rescpy(&D_800C3CF8[0], buffer, sizeof(Result_t));
        return 2;
    case 1:
        if (bHasError && i == 1) {
            bHasError = 0;
        }

        D_800AD089 = bHasError ? 5 : 1;
        rescpy(&D_800C3CF8[1], buffer, sizeof(Result_t));

        *D_800AD070 = 0;

        *D_800AD07C = 0;
        return 4;
    case 4:
        D_800AD08A = 4;
        D_800AD089 = D_800AD08A;
        rescpy(&D_800C3CF8[2], buffer, sizeof(Result_t));
        rescpy(&D_800C3CF8[1], buffer, sizeof(Result_t));
        return 4;
    case 5:
        D_800AD089 = 5;
        D_800AD088[0] = D_800AD089;
        rescpy(&D_800C3CF8[0], buffer, sizeof(Result_t));
        rescpy(&D_800C3CF8[1], buffer, sizeof(Result_t));
        return 6;
    }

    func_800987D4(D_80012154);
    func_8009884C(D_80012168, nReg);
    return 0;
}
