/* identical to func_80076F88 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_8008D2AC(s32);
void func_800771B8(s32, s32 *, s8 *);
s32 func_8008DD9C(u8, u8, u8);

typedef struct {
    s32 x;
    s32 y;
    s32 z;
} Pt3;

typedef struct {
    u8 pad0[0x2C];
    void *pLight;
} Room;

typedef struct {
    u8 pad0;
    u8 Mode[3];
    u8 Col[3][3];
    u8 Ambient[3];
    s16 Pos[3][3];
    u16 Range[3];
} LightCut;

extern Room *D_800CE2DC;
extern s16 D_800D47D8;

void func_80076F40(Pt3 *arg0) {
    s32 sp10[3];
    s8 sp20[3];
    LightCut *pLight;
    s32 i;
    s32 a1;

    pLight = (LightCut *) ((s8 *) D_800CE2DC->pLight + D_800D47D8 * 0x28);
    i = 0;
    do {
        if (pLight->Mode[i] == 0) {
            sp10[0] = (arg0->x - pLight->Pos[i][0]) >> 4;
            sp10[1] = (arg0->y - pLight->Pos[i][1]) >> 4;
            sp10[2] = (arg0->z - pLight->Pos[i][2]) >> 4;
            a1 = (pLight->Range[i] >> 4) - func_8008D2AC(sp10[0] * sp10[0] + sp10[2] * sp10[2]);
            if (a1 < 0) {
                a1 = 0;
            }
            if (pLight->Range[i] != 0) {
                sp20[0] = pLight->Col[i][0] * a1 / (pLight->Range[i] >> 4);
                sp20[1] = pLight->Col[i][1] * a1 / (pLight->Range[i] >> 4);
                sp20[2] = pLight->Col[i][2] * a1 / (pLight->Range[i] >> 4);
            } else {
                ((s32 *) sp20)[0] = 0;
            }
            func_800771B8(i, sp10, sp20);
        } else {
            sp10[0] = pLight->Pos[i][0];
            sp10[1] = pLight->Pos[i][1];
            sp10[2] = pLight->Pos[i][2];
            func_800771B8(i, sp10, (s8 *) pLight->Col[i]);
        }
        i += 1;
    } while (i < 3);
    func_8008DD9C(pLight->Ambient[0], pLight->Ambient[1], pLight->Ambient[2]);
}
