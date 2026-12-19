/* identical to func_80062E98 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u16 D_800CFBAE[];
typedef struct {
    /* 0x00 */ s32 f0;
    /* 0x04 */ u8 pad4;
    /* 0x05 */ u8 f5;
    /* 0x06 */ u8 state;
    u8 pad7[0xFF];
    /* 0x106 */ u8 f106;
    u8 pad107[0x45];
    /* 0x14C */ s32 f14C;
    u8 pad150[8];
    /* 0x158 */ s16 f158;
    /* 0x15A */ u16 f15A;
    u8 pad15C[0xE];
    /* 0x16A */ s8 f16A;
    u8 pad16B[0xD];
    /* 0x178 */ s32 *p178;
    /* 0x17C */ s32 pad17C;
    /* 0x180 */ s32 f180;
    /* 0x184 */ s32 f184;
    u8 pad188[8];
    /* 0x190 */ s32 *p190;
    /* 0x194 */ s32 *p194;
    u8 pad198[0x33];
    /* 0x1CB */ u8 f1CB;
    u8 pad1CC[7];
    /* 0x1D3 */ u8 f1D3;
} EM_WORK;

void func_80015350(void *arg0, s32 arg1, s32 arg2);
void func_8001569C(u8 *arg0, s16 arg1, s16 arg2);
s32 func_80015714(void *pEm, s32 Dir, s32 Add_dir);
void func_80015E7C(u8 *pEm, u8 *Kan, u8 *Seq, u32 R_flg);
u32 func_8002959C(u8 *arg0, u32 arg1, u32 arg2, u32 arg3);
void func_800772C4(s32 arg0, u32 arg1);
void func_8005C018(s32 arg0, s32 arg1, void *arg2);
extern u8 D_800D482C[];

s32 func_80062E70(EM_WORK *pEm) {
    u8 wk[2] = { 0, 3 };
    u32 v;
    u32 r;
    s32 t15;
    switch (pEm->state) {
    case 0:
        pEm->f14C = 0x70000;
        pEm->f1D3 |= 0x80;
        pEm->state = 1;
        /* fallthrough */
    case 1:
        func_8001569C((u8 *)pEm, pEm->f158, 0x50);
        if (func_80015714(pEm, pEm->f158, 0x28) == 0) {
            pEm->state = 2;
            func_8001569C((u8 *)pEm, pEm->f158, 0x50);
        }
        func_8002959C((u8 *)pEm, pEm->f180, pEm->f184, 0x200);
        goto end;
    case 2:
        t15 = pEm->f106 + (u8)pEm->f15A;
        pEm->f14C = wk[pEm->f16A] + 0x30000;
        pEm->state = 3;
        pEm->f106 = t15;
        if (pEm->f16A != 0) {
            pEm->f106 = t15 - ((u8)pEm->f15A << 1);
        }
        /* fallthrough */
    case 3:
        func_80015E7C((u8 *)pEm, (u8 *)pEm->p190, (u8 *)pEm->p194, 0);
        if (func_8002959C((u8 *)pEm, (u32)pEm->p190, (u32)pEm->p194, 0x400) != 0) {
            pEm->state = 4;
            pEm->f14C = wk[pEm->f16A] + 1;
            pEm->f15A -= 1;
            if ((s16)pEm->f15A == 0) {
                pEm->state = 5;
                pEm->f14C = wk[pEm->f16A] + 2;
            }
        }
        break;
    case 4:
        func_80015E7C((u8 *)pEm, (u8 *)pEm->p190, (u8 *)pEm->p194, 0);
        if (func_8002959C((u8 *)pEm, (u32)pEm->p190, (u32)pEm->p194, 0x200) != 0) {
            pEm->f15A -= 1;
            if ((s16)pEm->f15A != 0) {
                break;
            }
            pEm->state = 5;
            pEm->f14C = wk[pEm->f16A] + 2;
        }
        break;
    case 5:
        func_80015E7C((u8 *)pEm, (u8 *)pEm->p190, (u8 *)pEm->p194, 0);
        if (func_8002959C((u8 *)pEm, (u32)pEm->p190, (u32)pEm->p194, 0x200) != 0) {
            pEm->f0 &= ~8;
            pEm->f1D3 &= 0x7F;
            func_800772C4((s32)D_800D482C, pEm->f1CB);
            pEm->f5 = 6;
            pEm->state = 0;
        }
        break;
    default:
        goto end;
    }
    func_80015350(pEm, 0, 0);
end:
    v = *pEm->p178;
    r = v & 0x4000;
    if (r != 0) {
        func_8005C018(1, ((v & 0x2000) >> 13) * 3 + 4, pEm);
        r = D_800CFBAE[0] | 4;
        D_800CFBAE[0] = r;
    }
    return r;
}
