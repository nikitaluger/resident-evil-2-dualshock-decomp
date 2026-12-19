typedef struct {
    u8 f0;
    u8 f1;
    u8 f2;
    u8 f3;
} Strct800E8980;

void func_8008BEBC(Strct800E8980 *arg0);
extern u8 D_800CE5E1;
extern Strct800E8980 *gMovieAttrPtr;

void func_800333C4(u32 arg0) {
    if (D_800CE5E1 == 0) {
        {
            Strct800E8980 *p;

            p = gMovieAttrPtr;
            p->f0 = p->f2 = arg0;
        }
        {
            Strct800E8980 *p;

            p = gMovieAttrPtr;
            p->f3 = 0;
            p->f1 = 0;
        }
    } else {
        Strct800E8980 *p;
        u32 temp;

        p = gMovieAttrPtr;
        temp = arg0 >> 1;
        p->f3 = temp;
        p->f2 = temp;
        p->f1 = temp;
        p->f0 = temp;
    }
    func_8008BEBC(gMovieAttrPtr);
}
