/* identical to func_8007EC48 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 D_800EA208[];
extern s16 D_800EAD2A;
extern s16 D_800EAD30;

typedef struct CellStruct {
    u8 pad0[0x22];
    u8 f22;
    s8 f23;
    u8 pad24[0x24];
    s16 f48;
    s16 f4A;
    s16 f4C;
    s16 f4E;
    u8 pad50[8];
    s16 f58;
    s16 f5A;
    s16 f5C;
    s16 f5E;
    u8 pad60[0x38];
    s32 f98;
    s32 f9C;
    s32 fA0;
    s32 fA4;
    s32 fA8;
    s32 fAC;
} CellStruct;

void func_8007EC00(s32 arg0, s16 arg1, s16 arg2) {
int __repair_literal;
char __repair_stack_padding[16];

    s32 var_a3;
    s32 var_a2_2;

    D_800EAD2A = arg1;
    D_800EAD30 = arg2;
    var_a3 = 0;
__repair_literal = 0;

    if (arg1 > __repair_literal) {
        do {
            D_800EA208[var_a3] = arg0 + ((var_a3 * arg2) * 0xB0);
            var_a3 += 1;
        } while (var_a3 < arg1);
    }
    var_a3 = 0;
    if (D_800EAD2A > 0) {
        do {
            var_a2_2 = 0;
            if (D_800EAD30 > 0) {
                do {
                    ((CellStruct *)D_800EA208[var_a3])[var_a2_2].f98 = 0;
                    ((CellStruct *)D_800EA208[var_a3])[var_a2_2].f22 = 0xFF;
                    ((CellStruct *)D_800EA208[var_a3])[var_a2_2].f23 = 0;
                    ((CellStruct *)D_800EA208[var_a3])[var_a2_2].f48 = 0;
                    ((CellStruct *)D_800EA208[var_a3])[var_a2_2].f4A = 0;
                    ((CellStruct *)D_800EA208[var_a3])[var_a2_2].f9C = 0;
                    ((CellStruct *)D_800EA208[var_a3])[var_a2_2].fA0 = 0;
                    ((CellStruct *)D_800EA208[var_a3])[var_a2_2].f4C = 0;
                    ((CellStruct *)D_800EA208[var_a3])[var_a2_2].fAC = 0;
                    ((CellStruct *)D_800EA208[var_a3])[var_a2_2].fA8 = 0;
                    ((CellStruct *)D_800EA208[var_a3])[var_a2_2].fA4 = 0;
                    ((CellStruct *)D_800EA208[var_a3])[var_a2_2].f4E = 0;
                    ((CellStruct *)D_800EA208[var_a3])[var_a2_2].f58 = 0x7F;
                    ((CellStruct *)D_800EA208[var_a3])[var_a2_2].f5A = 0x7F;
                    ((CellStruct *)D_800EA208[var_a3])[var_a2_2].f5C = 0x7F;
                    ((CellStruct *)D_800EA208[var_a3])[var_a2_2].f5E = 0x7F;
                    var_a2_2 += 1;
                } while (var_a2_2 < D_800EAD30);
            }
            var_a3 += 1;
        } while (var_a3 < D_800EAD2A);
    }
}
