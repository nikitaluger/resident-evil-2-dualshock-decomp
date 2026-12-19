/* identical to func_80026ED8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
/* cleaned from m2c draft */
#ifndef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#endif

typedef struct {
    s16 x;
    s16 pad;
    s16 y;
} Scratch02C;

void func_800769B8(u8 *arg0, u8 *arg1, s32 arg2); /* matched callee */
void func_8007733C(s16 dir, s32 *p, s32 *q);       /* extern */
extern void *D_800CE2DC;
extern s32 D_800CFBE8;
extern s32 D_800CFBF0;
extern s16 D_800CFC26;
extern s16 D_800D47D8;
extern u8 D_800DF302[2];
extern u8 D_800DF304[2];
extern u8 D_800DF308[];
extern s32 D_800DF330;
extern s32 D_800DF334;
extern s32 D_800DF338;

void func_80026ED8(void) {
    s32 var_v0;
    u32 var_v1;
    u8 *temp_s1;
    Scratch02C *scratch;

    temp_s1 = (u8 *)M2C_FIELD(D_800CE2DC, s32 *, 0x2C) + (D_800D47D8 * 0x28);
    func_800769B8(&D_800DF308[0], temp_s1, 0x28);
    temp_s1[3] = 0;
    *(s16 *)(temp_s1 + 0x26) = 1;
    scratch = (Scratch02C *)0x1F80002C;
    scratch->x = 0x4B0;
    scratch->y = 0;
    func_8007733C(D_800CFC26, (s32 *)scratch, (s32 *)scratch);
    D_800DF334 = -0x960;
    D_800DF302[1] = 0xFF;
    D_800DF304[0] = 0xE6;
    D_800DF304[1] = 0xA0;
    D_800DF330 = D_800CFBE8 + scratch->x;
    D_800DF338 = D_800CFBF0 + scratch->y;
    switch (D_800DF302[0])
    {
    case 0:
    {
        s32 var_v0;
        u32 var_v1;
        if (temp_s1[0xA] < 0xFFU) {
            temp_s1[0xA] = 0xFF;
        }
        if (temp_s1[0xB] < D_800DF304[0]) {
            temp_s1[0xB] = D_800DF304[0];
        }
        var_v1 = D_800DF304[1];
        var_v0 = temp_s1[0xC] < var_v1;
        if (var_v0 != 0) {
            temp_s1[0xC] = (u8)var_v1;
        }
        D_800DF302[0] += 1;
        break;
    }

    case 1:
    {
        s32 var_v0;
        u32 var_v1;
        u8 col_lvl = 0x7F;
        if (temp_s1[0xA] < col_lvl) {
            temp_s1[0xA] = col_lvl;
        }
        var_v1 = D_800DF304[0] >> 1;
        if (temp_s1[0xB] < var_v1) {
            temp_s1[0xB] = (u8)var_v1;
        }
        var_v1 = D_800DF304[1] >> 1;
        var_v0 = temp_s1[0xC] < var_v1;
        if (var_v0 != 0) {
            temp_s1[0xC] = (u8)var_v1;
        }
        D_800DF302[0] += 1;
        break;
    }

}
    *(s16 *)(temp_s1 + 0x1C) = (s16)D_800DF330;
    *(s16 *)(temp_s1 + 0x1E) = (s16)D_800DF334;
    *(s16 *)(temp_s1 + 0x20) = (s16)D_800DF338;
    *(s16 *)(temp_s1 + 0x26) = 0x1770;
}
