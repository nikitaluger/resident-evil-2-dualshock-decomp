/* identical to func_80075A00 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern u8 D_800AB158[];
extern u8 D_800AB159[];
extern u8 D_800AB15A[];
extern u8 D_800AB15B[];
extern s8 D_800CBBE0;
extern s16 D_800D77EC;
extern s16 D_800D77F6;
extern s16 D_800DCB5C;
extern s16 D_800DCB5E;

s32 func_8008F7A4(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 func_8008F7E0(s32 arg0, s32 arg1);
void func_8008FA38(void *arg0);

void func_800759B8(s32 arg0) {
    u8 *p;
    
    s32 base_b1;
    s32 i;
    s32 v3;
    s32 __repair_v4_1;
    s32 v5;
s32 __repair_phase_v5;
    s32 flag;
    s32 c70;
    s32 clen;

    flag = arg0;
    __repair_phase_v5 = 0x8019C000;
    v5 = 2;
    i = 2;
    __repair_v4_1 = 4;
    v3 = 0x80;
    p = (u8 *)0x8019C20E;
loop1:
    i--;
    *(u8 *)(p - 0xB) = __repair_v4_1;
    *(u8 *)(p - 0xA) = v3; *(u8 *)(p - 9) = v3; *(u8 *)(p - 8) = v3; *(u8 *)(p - 7) = 0x66;
    *(u8 *)(p - 2) = 0;
    *(u8 *)(p - 1) = 0;
    *(s16 *)(p + 2) = 0x70;
    *(s16 *)(p + 4) = 0x48;
    *(s16 *)p = func_8008F7E0(0, 0x1E8);
    p += 0x14;
    if (i != 0) {
        goto loop1;
    }
    __repair_v4_1 = 0x8019C228;
    if (flag != 0) {
        c70 = 0x70;
        v3 = 0x48;
        i = 0x80;
        p = (u8 *)(__repair_phase_v5 + 0x16);
loop2:
        func_8008FA38((void *)__repair_phase_v5);
        *(u8 *)(p - 0xF) |= 2;
        *(u8 *)(p - 0xA) = 0;
        *(u8 *)(p - 9) = 0;
        *(u8 *)(p - 2) = c70;
        *(u8 *)(p - 1) = 0;
        *(u8 *)(p + 6) = 0;
        *(u8 *)(p + 7) = v3;
        *(u8 *)(p + 0xE) = c70;
        *(u8 *)(p + 0xF) = v3;
        *(u8 *)(p - 0x12) = i;
        *(u8 *)(p - 0x11) = i;
        *(u8 *)(p - 0x10) = i;
        *(s16 *)(p - 8) = func_8008F7E0(0, 0x1E8);
        __repair_phase_v5 += 0x28;
        *(s16 *)p = func_8008F7A4(1, 0, 0x1C0, 0x100);
        p += 0x28;
        v5--;
        if (v5 != 0) {
            goto loop2;
        }
        clen = 4;
        v5 = 0x64;
        v3 = 0x80;
        base_b1 = 0x20;
do {
        base_b1 -= 4;
        i = 2;
        p = (u8 *)(__repair_v4_1 + 0xE);
loop3i:
        *(u8 *)(p - 0xB) = clen;
        *(u8 *)(p - 7) = v5;
        *(u8 *)(p - 0xA) = v3;
        *(u8 *)(p - 9) = v3;
        *(u8 *)(p - 8) = v3;
        *(u8 *)(p - 2) = D_800AB158[base_b1];
        *(u8 *)(p - 1) = D_800AB159[base_b1];
        *(s16 *)(p + 2) = D_800AB15A[base_b1];
        *(s16 *)(p + 4) = D_800AB15B[base_b1];
        *(s16 *)p = func_8008F7E0(0, 0x1E4);
        p += 0x14;
        __repair_v4_1 += 0x14;
        i--;
        if (i != 0) {
            goto loop3i;
        }
        } while (base_b1 != 0);
        D_800DCB5C = 0x10;
        D_800DCB5E = 0xA;
        D_800D77EC = 0x70;
        D_800D77F6 = 0x48;
        D_800CBBE0 = 0;
    }
}
