void func_8002C7AC(void);
extern u16 Cut_no[];
extern s8 D_800D8CC9;
extern s8 D_800DFC1B;

void func_80054884(u16 arg0) {
    u16 temp_v1;

    temp_v1 = Cut_no[0];
    Cut_no[0] = arg0;
    D_800DFC1B = 1;
    D_800D8CC9 = (s8) temp_v1;
    func_8002C7AC();
}
