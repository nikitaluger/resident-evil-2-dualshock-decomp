void func_80097600(void *arg0);
void func_80097614(void *arg0, u8 arg1);
void func_80097654(void *arg0, u8 arg1);

void func_80096D50(u8 *arg0) {
    u8 temp_v1;

    temp_v1 = arg0[0x46];
    switch (temp_v1) {
    case 2:
        func_80097600(arg0);
        break;
    case 3:
        func_80097614(arg0, (s8)arg0[0xE4]);
        break;
    case 4:
        func_80097654(arg0, (s8)arg0[0x47]);
        break;
    }
}
