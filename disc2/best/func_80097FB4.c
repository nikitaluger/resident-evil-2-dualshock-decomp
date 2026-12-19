/* Partial candidate from function #25769804564 in project #6; rechecked locally. */
typedef struct Entry5 {
    u8 unk00;
    s8 unk01;
    u8 unk02;
    u8 unk03;
    s8 unk04;
} Entry5;
typedef struct PadObj3 {
    u8 pad00[4];
    Entry5 *unk04;
    u8 pad08[0x20];
    u8 *unk28;
    u8 pad2C[8];
    u8 unk34;
    u8 pad35[0x22];
    u8 unk57[6];
    u8 unk5D[0x89];
    u16 unkE6;
    u8 unkE8;
    u8 unkE9;
} PadObj3;
extern s32 D_800C39A0;
void func_8009881C(u8 *arg0, s32 arg1);
void func_80097FB4(PadObj3 *arg0) {
    s32 i;
    s32 count;
    s32 found;
    s32 mask;
    s32 j;
    s32 k;
    u8 *p1;
    u8 *p0;
    u8 *q1;
    u8 *q0;
    func_8009881C(arg0->unk57, 6);
    if ((arg0->unkE6 != 0) && (arg0->unk28 != NULL)) {
        if ((u8)arg0->unk34 < 7U) {
            count = arg0->unk34;
        } else {
            count = 6;
        }
        if (arg0->unkE9 != 0) {
            i = 0;
            
            do {
                found = 0;
                if (((u8 *)arg0->unk04)[i * 5 + 2] != 0) {
                    mask = 0xFF;
                } else {
                    mask = 1;
                }
                p1 = arg0->unk5D;
                p0 = arg0->unk28;
                j = 0;
                while (j < count) {
                    if ((*p1 == i) && (*p0 & mask)) {
                        found = 1;
                        break;
                    }
                    p1++;
                    p0++;
                    j++;
                }
                if (found != 0) {
                    s32 temp = D_800C39A0 + ((u8 *)arg0->unk04)[i * 5 + 3];
                    if (temp < 0x3D) {
                        D_800C39A0 = temp;
                    } else {
                        found = 0;
                    }
                    if (found != 0) {
                        q1 = arg0->unk5D;
                        q0 = arg0->unk57;
                        k = 0;
                        while (k < count) {
                            if (*q1 == i) {
                                *q0 = 1;
                            }
                            q1++;
                            q0++;
                            k++;
                        }
                    }
                }
                i++;
                
            } while (i < arg0->unkE9);
        }
    } else {
        u8 v = arg0->unkE8;
        if ((((u32)(v - 4) < 2U) || (v == 7)) && (arg0->unkE6 == 0) && ((u8)arg0->unk34 >= 2U)) {
            u8 *buf = arg0->unk28;
            if (((buf[0] & 0xC0) == 0x40) && (buf[1] & 1) && ((D_800C39A0 + 0xA) < 0x3D)) {
                arg0->unk57[1] = 1;
                arg0->unk57[0] = 1;
                D_800C39A0 += 0xA;
            }
        } else {
            if (arg0->unkE8 == 3) {
                arg0->unk57[0] = 1;
                return;
            }
            if (arg0->unkE6 == 0) {
                u8 *p = (u8 *)arg0 + 5;
                j = 5;
                do {
                    p[0x57] = 1;
                    j--;
                    p--;
                } while (j >= 0);
            }
        }
    }
}
