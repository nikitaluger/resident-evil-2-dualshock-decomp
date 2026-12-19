/* identical to func_80021E14 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    u8 Routine0;
    u8 Routine1;
    u8 Free0;
    u8 Free1;
    u8 pad4[0x10];
    s32 unk14;
    u8 pad18[6];
    u8 Type;
    u8 pad1F;
    u8 pad20[0x14];
    s16 Pos_x;
    s16 Pos_y;
    s16 Pos_z;
} ESP_WORK;

extern ESP_WORK *D_800DCB88;
extern void (*D_8009D824[])();
extern u8 D_8009DB00[];
extern u8 D_800CFD83[];
extern s16 D_800CFDC8;
extern s8 D_800CFDCA;
extern u8 D_800D4B3B[];
extern s32 D_800DCB80;

void *func_8004763C(s32 *, s32, s32);
s32 func_8005278C(s16, s16);
s32 func_8004FB78(s32 *, s32, s32, s32);
s32 func_8001CBE8(s32, s32, u8 *, void *);
void func_80039498(s32, s32);
void func_800395D4(s32, s32, s32, s32);

void func_80021E14(void) {
    s32 sp10[3];
    s32 ground;
    u8 *pl;
    u8 idx;

    sp10[0] = D_800DCB88->Pos_x;
    sp10[1] = D_800DCB88->Pos_y;
    sp10[2] = D_800DCB88->Pos_z;
    pl = (u8 *) func_8004763C(sp10, 600, 0x14);
    if (pl != NULL) {
        if (pl[8] < 0x10) {
            if ((D_800DCB88->Type & 8) != 0) {
                D_800CFD83[0] |= 0x80;
                D_800CFDC8 = 0x1518;
                D_800CFDCA = 0x1E;
            }
            func_80039498(8, 0);
            func_800395D4(0xE, 0xB4, 0x3C, 0);
        } else if ((D_800DCB88->Type & 8) != 0) {
            D_800D4B3B[0] |= 1;
        }
        D_8009D824[D_800DCB88->Free0]();
    } else {
        ground = func_8005278C(D_800DCB88->Pos_x, D_800DCB88->Pos_z);
        if ((ground != 0) && (ground < D_800DCB88->Pos_y)) {
            func_8001CBE8(0x030F2800, 0, D_8009DB00, &D_800DCB88->Pos_x);
            D_8009D824[D_800DCB88->Free0]();
        } else {
            sp10[0] = D_800DCB88->Pos_x;
            sp10[1] = D_800DCB88->Pos_y + 700;
            sp10[2] = D_800DCB88->Pos_z;
            ground = func_8004FB78(sp10, 2, 0x2000, 0);
            if (sp10[1] > ground) {
                func_8001CBE8(0x030F2800, 0, D_8009DB00, &D_800DCB88->Pos_x);
                D_8009D824[D_800DCB88->Free0]();
            } else {
                if (D_800DCB80 != 0) {
                    idx = (ground != D_800DCB88->unk14) ? D_800DCB88->Free0 : D_800DCB88->Free1;
                    D_8009D824[idx]();
                }
                D_800DCB88->unk14 = ground;
            }
        }
    }
}
