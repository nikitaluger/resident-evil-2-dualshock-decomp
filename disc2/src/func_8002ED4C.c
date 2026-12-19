/* identical to func_8002ED30 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    s16 m[3][3];
    s16 pad;
    s32 t[3];
} MATRIX;

typedef struct {
    u8 pad[0x24];
    s32 m24;
} Rec;

extern MATRIX D_800DCB60;
extern MATRIX D_8009DB00;
extern MATRIX D_800E2A48;
extern u8 *D_800CE2DC;
extern u8 D_800CFB35;
extern s16 D_800CFB36;
extern s16 D_800D47D8;

void func_8002E958(void *arg0, void *arg1, s32 arg2, s16 arg3);
void func_80076C68(void *arg0, void *arg1);
void func_8002CEB0(void *arg0, void *arg1, void *arg2);

void func_8002ED4C(void)
{
    MATRIX m;
    MATRIX save;
    MATRIX work;

    func_8002E958((void *)(((Rec *)D_800CE2DC)->m24 + (D_800D47D8 << 5)),
                  &work, D_800CFB35, D_800CFB36);
    save = D_800DCB60;
    func_80076C68(&work.m[0][2], &work.m[2][2]);
    m = D_8009DB00;
    {
        s32 v;
        if (D_800CFB35 != 2) {
            v = m.m[0][0];
            m.m[0][0] = -v;
        } else {
            v = m.m[1][1];
            m.m[1][1] = -v;
        }
    }
    func_8002CEB0(&m, &D_800DCB60, &D_800E2A48);
    D_800DCB60 = save;
}
