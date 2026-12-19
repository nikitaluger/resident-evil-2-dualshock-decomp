extern void *pRoom;
extern void *D_800CE334;
extern s32 gStatusFlags;
extern s16 D_800CFD04;
extern s16 D_800CFD4E[];
extern struct { void * value; } D_800CFE18;
extern u8 gRoomObjects[];

void checkSceAot(void *, s32, s32);

void func_8005264C(void) {
    s16 *p;
    s16 **q;
    u8 *s;
    u8 *end;

    p = D_800CFD4E;
    if (*p >= 0) {
        D_800CFD04 = 0;
        if (gStatusFlags & 0x200000) {
            checkSceAot(p - 0xAB, 1, 0x10);
        }
        checkSceAot(p - 0xAB, 1, 0);
        q = (s16 **)(p + 0x67);
        while ((void *)q != D_800CE334) {
            p = *q;
            do { if (*(s32 *)p & 1) {
                *(s16 *)((u8 *)p + 0x10C) = 0;
                checkSceAot(p, 2, 0);
            } } while (0);
            q++;
        }
        s = gRoomObjects;
        end = ((u8 *)pRoom)[2] * 0x1F8 + s;
        if (s < end) {
            do {
                if (*(s32 *)s & 1) {
                    *(s16 *)(s + 0x10C) = 0;
                    checkSceAot(s, 4, 0);
                }
                s += 0x1F8;
            } while (s < end);
        }
        if (*(s32 *)D_800CFE18.value & 1) {
            *(s16 *)((u8 *)D_800CFE18.value + 0x10C) = 0;
            checkSceAot(D_800CFE18.value, 8, 0);
        }
    }
}
