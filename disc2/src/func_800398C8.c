/* identical to func_800398AC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    u8 unk0;        /* 0x000 */
    u8 pad1[0x2D7];
    u8 count;       /* 0x2D8 */
    u8 sel;         /* 0x2D9 */
    u8 pad2[4];     /* 0x2DA */
    u8 flag;        /* 0x2DE */
    u8 pad3[5];     /* 0x2DF */
    u8 arr[16];     /* 0x2E4 */
} S398AC;

extern S398AC *D_800EA1F4;
extern u8 D_80010BA4;
s32 func_8003A2A8(s32);
void func_8003A588(u8);
s32 func_80039BA4(void);
s32 func_8003A2B4(s32, void *, s32 *);

s32 func_800398C8(u32 arg0, u32 arg1) {
    s32 sp10[2];
    S398AC *o;
    u32 i;

    o = D_800EA1F4;
    sp10[0] = 0;
    if (func_80039BA4() == 0) {
        return 0;
    }
    o->flag = 1;
    if (o->sel == 1) {
        o->count = 0;
        goto flush;
    }
    if (arg0 == 0) {
        switch (arg1) {
        case 0:
            o->arr[o->count] = o->sel;
            if (o->sel == 0x1A) {
                o->count = 1;
                func_8003A588(0x59);
            } else if (o->sel != 0xF) {
                return 0;
            } else {
                o->count = 1;
                func_8003A588(0x4E);
            }
            goto flush;
        case 1:
            o->arr[o->count] = o->sel;
            if (o->sel == 2) {
                o->count = 1;
                func_8003A588(0x41);
            } else if (o->sel == 3) {
                o->count = 1;
                func_8003A588(0x42);
            } else if (o->sel == 4) {
                o->count = 1;
                func_8003A588(0x43);
            } else if (o->sel == 5) {
                o->count = 1;
                func_8003A588(0x44);
            } else {
                return 0;
            }
            goto flush;
        case 2:
            o->count = 1;
            goto flush;
        default:
            return 0;
        }
    } else {
        switch (o->sel) {
        case 0x1C:
flush:
            func_8003A2B4(0, &D_80010BA4, sp10);
            for (i = 0; i < o->count; i++) {
                o->arr[i] = func_8003A2A8(o->arr[i]);
            }
            o->arr[i] = 0;
            o->count = 0;
            return 1;
        case 0x1D:
            if (o->count != 0) {
                o->unk0--;
                o->count--;
                func_8003A588(0x20);
            }
            return 0;
        default:
            if (o->count < arg0) {
                if (arg1 != 0) {
                    func_8003A588(0x2A);
                } else {
                    func_8003A588(func_8003A2A8(o->sel));
                }
                o->arr[o->count] = o->sel;
                o->unk0++;
                o->count++;
            }
            return 0;
        }
    }
}
