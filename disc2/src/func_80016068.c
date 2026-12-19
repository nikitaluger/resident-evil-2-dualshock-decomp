struct RECT {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
};
struct G_OT {
    u8 pad[4];
    u8 Ot2[0x3B0];
    u8 Cbuf_id;
};
extern u8 *D_800CE2E8;
extern struct G_OT D_800CE1E4;
void func_8008FBD4(s32 *arg0, struct RECT *arg1, u32 arg2, u32 arg3);

void func_80016068(u8 *T_data, u8 *T_seq, s32 *Prim, u8 *Set_timer, u8 *Set_seq_no) {
    u8 Timer_val;
    u8 *Td;
    u32 Tpage;
    u32 Off_v;
    struct RECT Rect;

    Timer_val = *Set_timer;
    if (Timer_val == 0) {
        Timer_val = *Set_seq_no;
        *Set_seq_no = Timer_val + 1;
        if (T_seq[(u8)(Timer_val + 1) * 2] == 0xFF) {
            *Set_seq_no = 0;
        }
        *Set_timer = T_seq[*Set_seq_no * 2 + 1];
        Tpage = ((u8 *)D_800CE2E8)[0x104];
        Td = T_data + T_seq[*Set_seq_no * 2] * 8;
        Off_v = 0;
        if (0xF < Tpage) {
            Tpage -= 0x10;
            Off_v = 0x100;
        }
        Tpage <<= 6;
        Rect.x = Td[0] + (Tpage + Td[4] * 0x40);
        Rect.y = Td[1] + Off_v;
        Rect.w = Td[2];
        Rect.h = Td[3];
        Tpage += Td[5] * 0x40;
        func_8008FBD4(Prim, &Rect, Tpage + Td[6], Td[7] | Off_v);
        {
            u8 *cid = D_800CE1E4.Ot2 + 0x3B0;
            u8 *ot = D_800CE1E4.Ot2;
            u32 *e = (u32 *)(ot + cid[0] * 64);
            Prim[0] = (Prim[0] & 0xFF000000) | (*e & 0xFFFFFF);
            *(u32 *)(ot + cid[0] * 64) = (*(u32 *)(ot + cid[0] * 64) & 0xFF000000) | ((u32)Prim & 0xFFFFFF);
        }
        do {
            Timer_val = *Set_timer;
        } while (0);
    }
    *Set_timer = Timer_val - 1;
}
