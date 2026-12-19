extern s32 D_800AD32C[];
extern s32 D_800AD330;
extern void (*D_800AD334)(s32, u8 *, void *);
extern s32 D_800AD338;
extern s32 D_800AD33C;

s32 func_8008AC54(void);
u8 func_8008B134(void);
void *func_8008B144(void);
s32 func_8008BEDC(void *arg0, s32 arg1);
s32 CdPosToInt(void *arg0);
void func_8008CBC4(void);
s32 func_8008CCA0(s32 arg0);

/**
 * CD read callback that tracks sector position, reports data-ready/data-end/error events through the
 * registered callback, and schedules retries on read errors.
 */
void CdReadyCallback(u8 arg0, u8 *arg1) {
    s32 sp10[4];
    s32 temp;
    s32 v;
    s32 masked;
    s32 *p32c;
    s32 one;

    p32c = D_800AD32C;
    if (*p32c == -1) {
        *p32c = CdPosToInt(func_8008B144());
    }
    masked = arg0 & 0xFF;
    one = 1;

    if (masked == one) {
        if (func_8008B134() & 0x20) {
            temp = func_8008CCA0(0);
            func_8008BEDC(sp10, 3);
            func_8008CCA0(temp);
            v = CdPosToInt(sp10);
            if (v == *p32c) {
                if ((D_800AD334 != NULL) && (D_800AD330 < v)) {
                    D_800AD334(1, arg1, sp10);
                    D_800AD330 = v;
                }
                D_800AD32C[0]++;
            } else {
                goto set_flag;
            }
        } else {
            if ((D_800AD334 != NULL) && (*p32c > D_800AD330)) {
                D_800AD334(1, arg1, sp10);
                D_800AD330 = *p32c;
            }
            D_800AD32C[0]++;
        }
    } else if ((arg0 & 0xFF) == 4) {
        if (D_800AD334 != NULL) {
            D_800AD334(4, arg1, sp10);
        }
    } else if (*arg1 & 0x10) {
        if (D_800AD334 != NULL) {
            D_800AD334(5, arg1, sp10);
        }
        return;
    } else {
        if ((func_8008AC54() == 0) && !(*arg1 & 0xA0)) {
set_flag:
            D_800AD338 = one;
        } else {
            goto check_end;
        }
    }

check_end:
    if (D_800AD338 == 1) {
        if ((D_800AD33C > 0) || (D_800AD33C == -1)) {
            func_8008CBC4();
            if (D_800AD33C > 0) {
                D_800AD33C--;
            }
        } else if (D_800AD334 != NULL) {
            D_800AD334(5, arg1, sp10);
        }
        D_800AD338 = 0;
    }
}
