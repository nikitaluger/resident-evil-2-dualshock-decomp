/* identical to func_80023554 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 func_8001CBE8(s32 arg0, s16 arg1, void *arg2, void *arg3);
void func_8001D68C(s32 arg0);
void func_8001DC30(void);
s32 func_8004FB78(s32 *arg0, s32 arg1, s32 arg2, s32 arg3);
s32 func_8005278C(s16 arg0, s16 arg1);

typedef struct {
    u8 unk_00;
    u8 unk_01;
    u8 pad02[4];
    u16 unk_06;
    u8 pad08;
    u8 unk_09;
    u8 pad0A[4];
    u16 unk_0E;
    u8 pad10[2];
    u16 unk_12;
    u8 pad14[4];
    u16 unk_18;
    u8 pad1A[7];
    u8 unk_21;
    s16 unk_22;
    u8 pad24[0x10];
    s16 unk_34;
    s16 unk_36;
    s16 unk_38;
    u16 unk_3A;
    u8 pad3C[0x40];
} S23554Obj;

extern S23554Obj D_800D8CA8[];
extern u8 D_8009DB00;
extern S23554Obj *D_800DCB88;

void func_80023554(void) {
    s32 sp10[3];
    s32 var_s0;
    s32 temp_s0;
    s32 temp_a0;
    s32 var_v0;
    s32 var_s1;
    s32 var_s3;
    u32 temp_v1;
    S23554Obj *temp_s2;
    S23554Obj *cur;

    func_8001DC30();
    var_s1 = 1;
    var_s3 = 10;
    temp_s2 = D_800DCB88;
    do {
        var_s1 += 1;
        if (!(var_s1 & 3)) {
            temp_v1 = func_8001CBE8(temp_s2->unk_3A | 0x1C020000, temp_s2->unk_22, &D_8009DB00, (u8 *)temp_s2 + 0x2C) & 0xFF;
            if (temp_v1 < 0xFF) {
                D_800DCB88 = &D_800D8CA8[temp_v1];
                var_s0 = var_s1;
                do {
                    func_8001D68C(1);
                    var_s0 -= 1;
                    D_800DCB88->unk_12 = 0;
                } while (var_s0 != 0);
                D_800DCB88->unk_18 = 0xB003;
                D_800DCB88->unk_12 = 6;
                D_800DCB88->unk_00 = 0;
                D_800DCB88->unk_01 = 0x44;
                sp10[0] = D_800DCB88->unk_34;
                sp10[1] = D_800DCB88->unk_36;
                sp10[2] = D_800DCB88->unk_38;
                temp_s0 = func_8005278C(D_800DCB88->unk_34, D_800DCB88->unk_38);
                temp_a0 = func_8004FB78(sp10, 2, 0x2000, 1);
                if (temp_s0 != 0) {
                    cur = D_800DCB88;
                    var_v0 = temp_s0 < cur->unk_36;
                } else {
                    cur = D_800DCB88;
                    var_v0 = temp_a0 < cur->unk_36;
                }
                if (var_v0 != 0) {
                    S23554Obj *cur2;
                    S23554Obj *cur3;

                    cur->unk_21 = var_s3;
                    var_s1 = 0;
                    cur2 = D_800DCB88;
                    cur2->unk_01 = 0;
                    cur2->unk_00 = 0;
                    cur2->unk_06 = 0x1000;
                    cur3 = D_800DCB88;
                    cur3->unk_0E = 0;
                    cur3->unk_09 = 0;
                }
            } else {
                var_s1 = 0;
            }
        }
    } while (var_s1 != 0);
    D_800DCB88 = temp_s2;
    temp_s2->unk_00 = 0x55;
    temp_s2->unk_18 = 0x8000;
    D_800DCB88->unk_01 = 0;
}
