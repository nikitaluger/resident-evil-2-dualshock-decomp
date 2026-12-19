/* identical to func_8008C938 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 D_800AD2E8[];
extern s32 D_800AD2EC;
extern void (*D_800AD2F0)(s32, u8 *, void *);
extern s32 D_800AD2F4;
extern s32 D_800AD2F8;

s32 func_8008AC0C(void);
u8 func_8008B0EC(void);
void *func_8008B0FC(void);
s32 func_8008BE94(void *arg0, s32 arg1);
s32 func_8008BFF8(void *arg0);
void func_8008CB7C(void);
s32 func_8008CC58(s32 arg0);

void func_8008C8F0(u8 arg0, u8 *arg1) {
    s32 sp10[4];
    s32 temp;
    s32 v;
    s32 masked;
    s32 *p32c;
    s32 one;

    p32c = D_800AD2E8;
    if (*p32c == -1) {
        *p32c = func_8008BFF8(func_8008B0FC());
    }
    masked = arg0 & 0xFF;
    one = 1;

    if (masked == one) {
        if (func_8008B0EC() & 0x20) {
            temp = func_8008CC58(0);
            func_8008BE94(sp10, 3);
            func_8008CC58(temp);
            v = func_8008BFF8(sp10);
            if (v == *p32c) {
                if ((D_800AD2F0 != NULL) && (D_800AD2EC < v)) {
                    D_800AD2F0(1, arg1, sp10);
                    D_800AD2EC = v;
                }
                D_800AD2E8[0]++;
            } else {
                goto set_flag;
            }
        } else {
            if ((D_800AD2F0 != NULL) && (*p32c > D_800AD2EC)) {
                D_800AD2F0(1, arg1, sp10);
                D_800AD2EC = *p32c;
            }
            D_800AD2E8[0]++;
        }
    } else if ((arg0 & 0xFF) == 4) {
        if (D_800AD2F0 != NULL) {
            D_800AD2F0(4, arg1, sp10);
        }
    } else if (*arg1 & 0x10) {
        if (D_800AD2F0 != NULL) {
            D_800AD2F0(5, arg1, sp10);
        }
        return;
    } else {
        if ((func_8008AC0C() == 0) && !(*arg1 & 0xA0)) {
set_flag:
            D_800AD2F4 = one;
        } else {
            goto check_end;
        }
    }

check_end:
    if (D_800AD2F4 == 1) {
        if ((D_800AD2F8 > 0) || (D_800AD2F8 == -1)) {
            func_8008CB7C();
            if (D_800AD2F8 > 0) {
                D_800AD2F8--;
            }
        } else if (D_800AD2F0 != NULL) {
            D_800AD2F0(5, arg1, sp10);
        }
        D_800AD2F4 = 0;
    }
}
