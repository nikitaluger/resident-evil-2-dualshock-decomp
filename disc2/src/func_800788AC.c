/* identical to func_800788F4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    u8 pad0[0x1A6];
    volatile u16 m1A6;
    volatile u16 m1A8;
    volatile u16 m1AA;
    u8 pad1AC[0x2];
    volatile u16 m1AE;
} SpuRegs;

extern void *D_800AB1D8;
extern u16 D_800AB1F0;
extern u8 D_80011DD8;
extern u8 D_80011DF8;
extern u8 D_80011E0C;

void func_80079144(void);
void func_8009884C(void *arg0, void *arg1);

void func_800788AC(u16 *arg0, u32 arg1) {
    u32 len;
    u16 *src;
    u16 saved;
    u16 ctrl;
    s32 chunk;
    s32 i;
    u32 n;

    len = arg1;
    src = arg0;
    saved = ((SpuRegs *)D_800AB1D8)->m1AE & 0x7FF;
    ((SpuRegs *)D_800AB1D8)->m1A6 = D_800AB1F0;
    func_80079144();
    while (len != 0) {
        chunk = 0x40;
        if (len < 0x41) {
            chunk = len;
        }
        for (i = 0; i < chunk; i += 2) {
            ((SpuRegs *)D_800AB1D8)->m1A8 = *src++;
        }
        ctrl = ((SpuRegs *)D_800AB1D8)->m1AA;
        ctrl = (ctrl & 0xFFCF) | 0x10;
        ((SpuRegs *)D_800AB1D8)->m1AA = ctrl;
        func_80079144();
        n = 0;
        while (((SpuRegs *)D_800AB1D8)->m1AE & 0x400) {
            if (++n >= 0xF01) {
                func_8009884C(&D_80011DD8, &D_80011DF8);
                break;
            }
        }
        func_80079144();
        len -= chunk;
        func_80079144();
    }
    ctrl = ((SpuRegs *)D_800AB1D8)->m1AA;
    n = 0;
    ctrl &= 0xFFCF;
    ((SpuRegs *)D_800AB1D8)->m1AA = ctrl;
    while ((((SpuRegs *)D_800AB1D8)->m1AE & 0x7FF) != saved) {
        if (++n >= 0xF01) {
            func_8009884C(&D_80011DD8, &D_80011E0C);
            break;
        }
    }
}
