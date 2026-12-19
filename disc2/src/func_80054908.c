/* identical to func_80054930 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;
} SCE_TASK;

typedef struct {
    unsigned char Be_flg;
    unsigned char pad1;
    unsigned char Fcut;
    unsigned char Fcut2;
    unsigned char pad3[0x10];
} VCUT;

typedef struct {
    unsigned char pad[0x28];
    VCUT *pVcut;
} ROOM;

extern ROOM *D_800CE2DC;
extern unsigned char *D_800CE2F4;

void func_8002C7C8(u8 arg0);

u32 func_80054908(SCE_TASK *pSce) {
    VCUT *pCcut;
    s32 from;
    s32 to;
    u8 c;
    s32 b;

    pCcut = D_800CE2DC->pVcut;
    from = pSce->Data[1];
    to = pSce->Data[2];
    c = pCcut->Fcut;
    if ((c & 0xFF) != 0xFF) {
        do {
            if ((c & 0xFF) == from) {
                pCcut->Fcut = to;
            } else if ((c & 0xFF) == to) {
                pCcut->Fcut = from;
            }
            b = pCcut->Fcut2;
            if (b == from) {
                pCcut->Fcut2 = to;
            } else if (b == to) {
                pCcut->Fcut2 = from;
            }
            pCcut++;
            c = pCcut->Fcut;
        } while (c != 0xFF);
    }
    if (D_800CE2F4[2] == from) {
        func_8002C7C8(to);
    }
    pSce->Data += 3;
    return 1;
}
