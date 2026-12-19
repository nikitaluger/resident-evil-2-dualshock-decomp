/* identical to func_800333C4 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
} Strct800E8980;

void func_8008BE74(Strct800E8980 *arg0);
extern u8 D_800CE599;
extern Strct800E8980 *D_800E8938;

void func_800333E0(u32 arg0) {
    if (D_800CE599 == 0) {
        {
            Strct800E8980 *p;

            p = D_800E8938;
            p->f0 = p->f2 = arg0;
        }
        {
            Strct800E8980 *p;

            p = D_800E8938;
            p->f3 = 0;
            p->f1 = 0;
        }
    } else {
        Strct800E8980 *p;
        u32 temp;

        p = D_800E8938;
        temp = arg0 >> 1;
        p->f3 = temp;
        p->f2 = temp;
        p->f1 = temp;
        p->f0 = temp;
    }
    func_8008BE74(D_800E8938);
}
