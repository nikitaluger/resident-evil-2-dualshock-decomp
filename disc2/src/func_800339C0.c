/* identical to func_800339A4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct S39_Obj {
    s32 m0;
    u8 pad4[0x14C - 4];
    s32 m14C;
    u8 pad150[0x180 - 0x150];
    s32 m180;
    s32 m184;
    u8 pad188[0x198 - 0x188];
    s32 m198;
    u8 pad19C[0x204 - 0x19C];
    void (*fp204)(void *);
    void (*fp208)(void *);
} S39_Obj;
typedef struct S39_G {
    u8 pad0[0x3C];
    u8 m3C;
    u8 pad3D[2];
    u8 m3F;
} S39_G;
extern void *D_800CE2E8;
extern S39_Obj *D_800CFDCC;
extern u8 D_800DCBD4;
extern S39_G D_800DCB98;

s32 func_8002959C(void *arg0, s32 arg1, s32 arg2, s32 arg3);
void func_80027160(void *arg0, s32 arg1, s32 arg2, void *arg3);
void func_8002C1A0(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_8002C2B0(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void func_80031FB0(s32 arg0);
void func_800345A8(void);

void func_800339C0(void) {
    S39_Obj *obj;
    S39_G *g;
    u8 *pCount;
    void (*fp)(void *);

    obj = D_800CFDCC;
    D_800CE2E8 = obj;
    g = &D_800DCB98;
    if (D_800DCBD4 != 0) {
        pCount = &g->m3C;
        do {
            if (g->m3F & 0x40) {
                func_8002959C(obj, obj->m180, obj->m184, 0x200);
            } else {
                if (g->m3C == 0xA) {
                    obj->m14C = 0x70001;
                    func_8002959C(obj, obj->m180, obj->m184, 0x200);
                }
                if (g->m3C < 0xA) {
                    func_8002959C(obj, obj->m180, obj->m184, 0x200);
                } else {
                    func_8002959C(obj, obj->m180, obj->m184, 0x100);
                }
            }
            func_8002C1A0(0x200, 0, 6, 1);
            func_8002C2B0(0, 0x400, 0xFFFFFF, 0);
            func_8002C1A0(0x203, 0, 7, 3);
            func_8002C2B0(3, 0x400, 0xFFFFFF, 0);
            func_800345A8();
            fp = obj->fp204;
            if (fp != NULL) {
                fp(obj);
            }
            func_80027160(obj, obj->m198, obj->m0, (u8 *)obj + 0x38);
            fp = obj->fp208;
            if (fp != NULL) {
                fp(obj);
            }
            func_80031FB0(1);
            (*pCount)--;
        } while (g->m3C != 0);
    }
    g->m3C = 0x3C;
}
