/* identical to func_8008B6E0 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
extern s32 D_800AD1F4;
extern u8 D_800AD1F8;
extern u8 D_800AD1F9;
extern u8 D_800AD222;
extern s32 D_800AD210;
extern s32 D_800AD214;
extern u8 D_800AD221;
extern u8 D_800AD226;
extern u8 D_800AD227;
extern s32 D_800AD234;
extern s32 (*volatile D_800C3EC4)(s32 arg0, u8 *arg1);
typedef struct { u8 b[4]; } S4copy;

s32 func_8008B698(s32 arg0, u8 *arg1) {
    s32 temp_a2;
    u8 *temp_a3;
    u8 v8;
    s32 temp;
    s32 var_v0;

    temp_a3 = arg1;
    temp_a2 = arg0;
    if ((temp_a2 & 0xFF) == 2) {
        v8 = D_800AD1F8;
        temp = v8 & 0xFF;
        if (temp == 0xE) {
            if ((D_800AD221 ^ D_800AD1F9) & 0x80) {
                D_800AD214 = 0xF;
                D_800AD210 = 2;
                D_800AD234 = 3;
            } else {
                D_800AD210 = 1;
                D_800AD214 = 0xB;
            }
            D_800AD221 = D_800AD1F9;
        } else if (temp == 3) {
            D_800AD210 = 2;
            D_800AD214 = 0x10;
            D_800AD227 = v8;
        } else if ((temp == 6) || (temp == 0x1B)) {
            D_800AD210 = 2;
            D_800AD214 = 0x11;
            D_800AD227 = v8;
        } else {
            switch (temp) {
            case 2:
                *(S4copy *)&D_800AD222 = *(S4copy *)&D_800AD1F9;
                break;
            case 21:
            case 22:
                D_800AD226 = D_800AD1F8;
                break;
            case 3:
            case 6:
            case 27:
                D_800AD227 = D_800AD1F8;
                break;
            default:
                break;
            }
            D_800AD210 = 1;
            D_800AD214 = 0xB;
        }
    } else if (*temp_a3 & 0x10) {
        D_800AD210 = 2;
        D_800AD214 = 0xC;
    } else {
        D_800AD210 = 1;
        D_800AD214 = 0xB;
    }
    var_v0 = (s32)D_800C3EC4;
    if (var_v0 != 0) {
        var_v0 = D_800AD1F4;
        if (var_v0 != 0) {
            var_v0 = D_800C3EC4(temp_a2 & 0xFF, temp_a3);
        }
    }
    return var_v0;
}
