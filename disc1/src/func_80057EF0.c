typedef struct {
    unsigned char pad[0x1C];
    unsigned char *Data;
} SCE_TASK;

typedef struct {
    short x;
    short y;
    short w;
    short h;
} RECT;

typedef struct {
    short Kido;
    unsigned char pad[0x4A];
} FADE;

extern FADE D_800DFC1C[];

void func_8002C1A0(int, short, unsigned char, int);
void func_8002C2B0(unsigned char, int, int, RECT *);

int func_80057EF0(SCE_TASK *pSce) {
    unsigned char *pData;
    unsigned int Idx;
    short Add;
    unsigned short Add_u;
    short *pFade;
    RECT Rc;

    pData = pSce->Data;
    Idx = pData[1];
    Add = *(short *) (pData + 4);
    Add_u = (unsigned short) Add;
    Rc.w = 0x140;
    Rc.x = 0;
    Rc.y = 0;
    Rc.h = 0xF0;
    func_8002C1A0((unsigned short) (Idx | (pData[2] << 8)), Add, pData[3], 7);
    func_8002C2B0(pData[1], 0, 0, &Rc);
    pFade = &D_800DFC1C[Idx].Kido;
    if (Add != 0) {
        if (Add < 1) {
            *pFade = (short) (Add_u - 0x8000);
        } else {
            *pFade = 0;
        }
    }
    pSce->Data = pData + 6;
    return 1;
}
