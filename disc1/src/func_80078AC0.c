extern void *spuRegs;
extern s32 D_800AB26C;
extern void (*volatile D_800AB254)(void);
void spuDelay(void);
void func_800956D4(u32 arg0, s32 arg1);

void func_80078AC0(void) {
    u32 var_v1;

    if (D_800AB26C == 0) {
        spuDelay();
    }
    *(volatile u16 *)((u8 *)spuRegs + 0x1AA) &= 0xFFCF;
    var_v1 = 0;
    if ((*(volatile u16 *)((u8 *)spuRegs + 0x1AA) & 0x30) != 0) {
        while (1) {
            var_v1++;
            if (var_v1 >= 0xF01) {
                break;
            }
            if ((*(volatile u16 *)((u8 *)spuRegs + 0x1AA) & 0x30) == 0) {
                var_v1--;
                break;
            }
        }
    }
    if (D_800AB254 != NULL) {
        D_800AB254();
    } else {
        func_800956D4(0xF0000009, 0x20);
    }
}
