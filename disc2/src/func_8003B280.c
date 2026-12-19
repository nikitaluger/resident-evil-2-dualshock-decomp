/* identical to func_8003B264 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
void func_8003B804(s32 arg0, s32 arg1);
typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;

extern s32 D_800A3E44;
extern s32 D_800A3E48;
extern u8 D_800A3E4C;
extern s8 D_800C3B18;
extern s8 D_800C3B1C;
extern u16 D_800CE2BE;
extern s32 D_800CE2C4;
extern s32 D_800CE2E4[];
extern s32 D_800CFB90[];
extern u8 D_800CFB34;
extern u8 D_800D41ED;
extern u8 D_800D41EE;
extern u8 *D_800EA1F4;
extern s32 D_80010D0C[];
extern s32 D_80010D28[];
extern s32 D_80010D60[];
extern s32 D_80010D8C[];
extern s32 D_80010DB4[];
extern s32 D_80010DCC[];
extern s32 D_80010DD4[];
extern s32 D_80010E08[];
extern s32 D_80010E24[];
extern s32 D_80010E4C[];
extern s32 D_80010E68[];

s32 func_80039EF0(void);
void func_8003B804(s32, s32);
void func_8003A2B4(s32, s32 *, s32 *);
s32 func_800398C8(s32, s32);
s32 func_800987FC(s32, s32 *);
void func_8003A684(void);
void func_800772C4(s32, s32);
void func_8003B934(s32);
void func_8003A6C8(s32);
s32 func_8003A7B0(s32);

void func_8003B280(void) {
    u8 *s0;
    s32 v;

    s0 = D_800EA1F4;
    if (func_80039EF0() == 0) {
        switch (D_800A3E4C) {
        case 0:
            if (D_800A3E48 != 0 && (D_800CE2C4 & 0x1000)) {
                D_800A3E44 = 1;
            }
            break;
        case 1:
            if (D_800A3E48 != 0) {
                if (D_800CE2BE & 0xF0) {
                    D_800A3E44 = 1;
                }
                if (D_800CE2BE & 0xF) {
                    D_800A3E44 = 1;
                }
            }
            break;
        }
        if (D_800A3E44 != 0) {
            D_800C3B1C = 0;
            D_800C3B18 = 0;
        }
        v = D_800D41ED;
        switch (v) {
        case 0: {
            s32 *cp = D_800CE2E4;
            s0 = D_800EA1F4 = (u8 *)cp[0];
            cp[0] = (s32)s0 + 0x53E0;
            if (D_800CFB90[0] & 0x200) {
                func_8003B804(D_800CFB34 >> 4, 0);
                func_8003A2B4(0, D_80010D0C, &D_800A3E48);
            } else {
                func_8003B804(D_800CFB34 >> 4, 1);
            }
            D_800A3E48 = 0;
            D_800A3E44 = 0;
            if (D_800CFB90[0] & 0x200) {
                D_800D41ED = 8;
                break;
            }
            D_800D41ED = 1;
        }
        /* fall through */
        case 1:
            do { func_8003A2B4(1, D_80010D28, &D_800A3E48); } while (0);
            if (D_800A3E48 != 0) {
                D_800D41ED = 2;
            }
            break;
        case 2:
            func_8003A2B4(1, D_80010D60, &D_800A3E48);
            if ((D_800A3E48 & D_800A3E44) != 0) {
                D_800D41ED = 3;
            }
            break;
        case 3:
            func_8003A2B4(1, D_80010D8C, &D_800A3E48);
            if (D_800A3E48 != 0) {
                D_800D41ED = 4;
            }
            break;
        case 4:
            func_8003A2B4(1, D_80010DB4, &D_800A3E48);
            if ((D_800A3E48 & D_800A3E44) != 0) {
                D_800D41ED = 5;
                D_800D41EE = 1;
            }
            break;
        case 5:
            if (func_800398C8(8, 0) != 0) {
                D_800D41EE = 2;
                if (func_800987FC((s32)(s0 + 0x2E4), D_80010DCC) == 0) {
                    D_800D41ED = 7;
                    func_8003A684();
                } else {
                    D_800D41ED = 6;
                }
            }
            break;
        case 6:
            func_8003A2B4(1, D_80010DD4, &D_800A3E48);
            if ((D_800A3E48 & D_800A3E44) != 0) {
                D_800D41ED = 4;
            }
            break;
        case 7:
            func_8003A2B4(1, D_80010E08, &D_800A3E48);
            if ((D_800A3E48 & D_800A3E44) != 0) {
                D_800CFB90[0] |= 0x200;
                func_800772C4((s32)D_800CFB90 + 0x4C7C, 0x5B);
                D_800D41ED = 0xC;
            }
            break;
        case 8:
            func_8003A2B4(1, D_80010E24, &D_800A3E48);
            if (D_800A3E48 != 0) {
                D_800D41ED = 9;
            }
            break;
        case 9:
            func_8003A2B4(1, D_80010E4C, &D_800A3E48);
            if ((D_800A3E48 & D_800A3E44) != 0) {
                D_800D41ED = 0xA;
            }
            break;
        case 0xA:
            func_8003A2B4(1, D_80010E68, &D_800A3E48);
            if ((D_800A3E48 & D_800A3E44) != 0) {
                D_800CFB90[0] &= ~0x200;
                func_8003B934(1);
                return;
            }
            break;
        case 0xB:
            func_8003B934(1);
            return;
        case 0xC:
            func_8003B934(0);
            return;
        }
        if (s0[0x2D9] == 1) {
            s0[0x2D9] = 0;
            D_800D41ED = 0xB;
        }
    }
    if ((D_800A3E44 & D_800A3E48) || v != D_800D41ED) {
        D_800A3E48 = 0;
        D_800A3E44 = 0;
        D_800C3B1C = 0;
        D_800C3B18 = 0;
    }
    func_8003A6C8(1);
    func_8003A7B0(0x16C);
}
