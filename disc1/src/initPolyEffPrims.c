s32 getTPage(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 getClut(s32 arg0, s32 arg1);
void setPrimSemiTrans(void *arg0, s32 arg1);
extern char gPolyEffWork[];
extern s32 *gPolyEff;
extern s16 D_800DBB9C;
extern s16 gPolyEffDirAngle;
extern s16 D_800DBBA0;
extern s16 D_800DBBA4;
extern s16 D_800DBBA6;
extern s16 D_800DBBA8;
extern char D_800DBBB0[];
extern s32 D_800DBBB4;
extern u8 D_800DBBBC;
extern u8 D_800DBBBD;
extern s16 D_800DBBBE;
extern s32 D_800DBBC0;
extern u8 D_800DBBC8;
extern u8 D_800DBBC9;
extern s16 D_800DBBCA;
extern s32 D_800DBBCC;
extern u8 D_800DBBD4;
extern u8 D_800DBBD5;
extern s32 D_800DBBD8;
extern u8 D_800DBBE0;
extern u8 D_800DBBE1;
extern s32 D_800DBBE8;
extern u8 D_800DBBFD;
extern u8 D_800DBBF1;
extern s16 D_800DBBF2;
extern s32 D_800DBBF4;
extern u8 D_800DBBFC;
extern u8 D_800DBBF0;
extern s16 D_800DBBFE;
extern s32 D_800DBC00;
extern u8 D_800DBC08;
extern u8 D_800DBC09;
extern s32 D_800DBC0C;
extern u8 D_800DBC14;
extern u8 D_800DBC15;

/**
 * Initializes the shared effect polygon templates: sets both GT4 primitives' texture page and CLUT,
 * sizes, vertex colours and base RGB, clears the direction angles and points the vertex table at the
 * unit quad table. Used by the effect draw and reset routines.
 */
void initPolyEffPrims(void) {
    setPrimSemiTrans(D_800DBBB0, 1);
    setPrimSemiTrans(D_800DBBB0 + 0x34, 1);
    D_800DBBCA = getTPage(2, 0, 0x40, 0xF0);
    D_800DBBBE = getClut(0, 0x1E2);
    D_800DBBFE = getTPage(2, 0, 0x40, 0);
    D_800DBBF2 = getClut(0, 0x1E2);
    D_800DBBBC = 0x20;
    D_800DBBBD = 0x20;
    D_800DBBC9 = 0x20;
    D_800DBBD4 = 0x20;
    D_800DBBF0 = 0x20;
    D_800DBBF1 = 0x20;
    D_800DBBC8 = 0xA0;
    D_800DBBFD = 0x20;
    D_800DBC08 = 0x20;
    D_800DBBD5 = 0xA0;
    D_800DBBE0 = 0xA0;
    D_800DBBE1 = 0xA0;
    D_800DBBFC = 0xA0;
    D_800DBC09 = 0xA0;
    D_800DBC14 = 0xA0;
    D_800DBC15 = 0xA0;
    D_800DBBB4 &= 0xFF000000;
    D_800DBBC0 = (D_800DBBC0 & 0xFF000000) | 0x404040;
    D_800DBBCC = (D_800DBBCC & 0xFF000000) | 0x808080;
    D_800DBBD8 = (D_800DBBD8 & 0xFF000000) | 0xF0F0F0;
    D_800DBBE8 &= 0xFF000000;
    D_800DBBF4 = (D_800DBBF4 & 0xFF000000) | 0x404040;
    D_800DBC00 = (D_800DBC00 & 0xFF000000) | 0x808080;
    D_800DBC0C = (D_800DBC0C & 0xFF000000) | 0xF0F0F0;
    D_800DBB9C = 0;
    gPolyEffDirAngle = 0;
    D_800DBBA0 = 0;
    D_800DBBA4 = 0;
    D_800DBBA6 = 0;
    D_800DBBA8 = 0;
    gPolyEff = (s32)gPolyEffWork;
}
