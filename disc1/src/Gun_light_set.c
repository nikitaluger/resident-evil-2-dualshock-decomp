/* cleaned from m2c draft */
#ifndef M2C_FIELD
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#endif

typedef struct {
    s16 x;
    s16 pad;
    s16 y;
} Scratch02C;

void mem_cpy(u8 *arg0, u8 *arg1, s32 arg2); /* matched callee */
void Rot_vector(s16 dir, s32 *p, s32 *q);       /* extern */
extern void *gCurrentRoom;
extern s32 Player_Pos_x;
extern s32 Player_Pos_z;
extern s16 gPlayerFacingY;
extern s16 gCutNo;
extern u8 Plight_cnt[2];
extern u8 Plight_col_gb[2];
extern u8 Plight_bak[];
extern s32 Plight_pos_x;
extern s32 Plight_pos_y;
extern s32 Plight_pos_z;

/**
 * Updates the player's gun light for the current cut. It backs up the cut entry, computes the light
 * position 1200 units in front of the player from the player's facing angle, sets the light height and
 * colour, then fades the cut entry's colour in over two frames and writes the light position and range
 * back into the entry.
 */
void Gun_light_set(void) {
    s32 var_v0;
    u32 var_v1;
    u8 *temp_s1;
    Scratch02C *scratch;

    temp_s1 = (u8 *)M2C_FIELD(gCurrentRoom, s32 *, 0x2C) + (gCutNo * 0x28);
    mem_cpy(&Plight_bak[0], temp_s1, 0x28);
    temp_s1[3] = 0;
    *(s16 *)(temp_s1 + 0x26) = 1;
    scratch = (Scratch02C *)0x1F80002C;
    scratch->x = 0x4B0;
    scratch->y = 0;
    Rot_vector(gPlayerFacingY, (s32 *)scratch, (s32 *)scratch);
    Plight_pos_y = -0x960;
    Plight_cnt[1] = 0xFF;
    Plight_col_gb[0] = 0xE6;
    Plight_col_gb[1] = 0xA0;
    Plight_pos_x = Player_Pos_x + scratch->x;
    Plight_pos_z = Player_Pos_z + scratch->y;
    switch (Plight_cnt[0])
    {
    case 0:
    {
        s32 var_v0;
        u32 var_v1;
        if (temp_s1[0xA] < 0xFFU) {
            temp_s1[0xA] = 0xFF;
        }
        if (temp_s1[0xB] < Plight_col_gb[0]) {
            temp_s1[0xB] = Plight_col_gb[0];
        }
        var_v1 = Plight_col_gb[1];
        var_v0 = temp_s1[0xC] < var_v1;
        if (var_v0 != 0) {
            temp_s1[0xC] = (u8)var_v1;
        }
        Plight_cnt[0] += 1;
        break;
    }

    case 1:
    {
        s32 var_v0;
        u32 var_v1;
        u8 col_lvl = 0x7F;
        if (temp_s1[0xA] < col_lvl) {
            temp_s1[0xA] = col_lvl;
        }
        var_v1 = Plight_col_gb[0] >> 1;
        if (temp_s1[0xB] < var_v1) {
            temp_s1[0xB] = (u8)var_v1;
        }
        var_v1 = Plight_col_gb[1] >> 1;
        var_v0 = temp_s1[0xC] < var_v1;
        if (var_v0 != 0) {
            temp_s1[0xC] = (u8)var_v1;
        }
        Plight_cnt[0] += 1;
        break;
    }

}
    *(s16 *)(temp_s1 + 0x1C) = (s16)Plight_pos_x;
    *(s16 *)(temp_s1 + 0x1E) = (s16)Plight_pos_y;
    *(s16 *)(temp_s1 + 0x20) = (s16)Plight_pos_z;
    *(s16 *)(temp_s1 + 0x26) = 0x1770;
}
