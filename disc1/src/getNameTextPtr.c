extern char gSystemFlg[];
extern u8 D_800A9E1D[];
extern u16 D_8009ECAE[];
extern u16 D_8009EBAC[];
extern u16 D_8009E53A[];
extern u16 D_8009E438[];
extern u8 D_8009E550[];
extern u8 D_8009DF3C[];

s32 Check_event_flg(void *, u32);

void *getNameTextPtr(s32 arg0) {
    u16 var_v1;
    u32 temp_s0;

    temp_s0 = D_800A9E1D[(arg0 & 0xFF) * 8];
    if ((*(s32 *)gSystemFlg & 0x840) == 0x40) {
        if ((temp_s0 != 0) && (Check_event_flg(gSystemFlg + 0x4D78, temp_s0) != 0)) {
            return D_8009E550 + D_8009ECAE[temp_s0];
        }
        return D_8009E550 + D_8009EBAC[arg0 & 0xFF];
    }
    if ((temp_s0 != 0) && (Check_event_flg(gSystemFlg + 0x4D78, temp_s0) != 0)) {
        var_v1 = D_8009E53A[temp_s0];
    } else {
        var_v1 = D_8009E438[arg0 & 0xFF];
    }
    return D_8009DF3C + var_v1;
}
