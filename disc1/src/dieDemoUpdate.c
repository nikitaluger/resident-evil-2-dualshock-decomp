#define VOID void
typedef unsigned char UCHAR;
typedef unsigned short USHORT;
typedef short SHORT;
typedef unsigned long ULONG;
typedef long LONG;
typedef signed char SCHAR;
typedef void *MATRIX;

typedef struct {
    USHORT end_flg;
    USHORT ViewR;
    LONG View_p[3];
    LONG View_r[3];
    ULONG *pSp;
} RCUT;

typedef struct {
    SHORT Radius;
    SHORT P_radius;
    SHORT Addpos;
    SHORT Prad;
    SHORT P_theta;
    SHORT Mrad;
    SHORT M_theta;
    SHORT P_viewp;
    USHORT Wait_ctr;
    SHORT R_obj;
    SHORT R_ptr;
    SHORT Free;
} CUTINFO;

typedef struct {
    SHORT Addpos;
    USHORT Rno;
    SHORT Ctr;
    SHORT Free;
    RCUT Rcut;
    LONG Radius;
    SHORT Theta;
    USHORT Prad;
    LONG P_radius;
    UCHAR Free2;
    UCHAR S_trans_flg;
    USHORT Daddpos;
    SHORT Wait_ctr;
    UCHAR pad[2];
    CUTINFO *pCutinfo;
} DIEDEMO;

typedef struct {
    UCHAR nSprite;
    UCHAR nCut;
    UCHAR nOmodel;
} ROOM_WORK_MIN;

typedef struct {
    UCHAR pad[8];
    UCHAR Id;
} ENEMY_WORK_MIN;

typedef struct {
    ULONG Be_flg;
    UCHAR pad[0x1B0];
    ENEMY_WORK_MIN *pEnemy_ptr;
} PLAYER_MIN;

typedef struct {
    ULONG Be_flg;
    UCHAR pad[0x7C];
    void *pSuper;
    UCHAR pad2[0x1F8 - 0x84];
} OBJ_MODEL_WORK_MIN;

typedef struct {
    UCHAR pad0[0x213C];
    ROOM_WORK_MIN *gCurrentRoom;
    UCHAR pad1[0x398C - 0x2140];
    ULONG System_flg;
    UCHAR pad2[0x39F0 - 0x3990];
    ULONG Status_flg;
    ULONG Stop_flg;
    UCHAR pad3[0x3A10 - 0x39F8];
    PLAYER_MIN Player;
    UCHAR pad4[0x413C - 0x3A10 - 0x1B8];
    OBJ_MODEL_WORK_MIN Ob_model[32];
    UCHAR pad5[0x82B9 - (0x413C + 0x3F00)];
    UCHAR Vib_stop_flg;
} GLOBAL_MIN;

extern GLOBAL_MIN gGame;
#define G gGame

extern DIEDEMO D_80193870;
#define Diedemo D_80193870
extern UCHAR gIdentityMatrix[];

#define SysFlag(mask) (G.System_flg & (mask))
#define StatFlag(mask) (G.Status_flg & (mask))
#define SYS_TIMER_EXPIRED (1UL << 2)
#define SYS_DIE_BLOOD (1UL << 8)
#define SYS_PSP_OFF (1UL << 20)
#define STAT_VOICE_OVER (1UL << 5)
#define STOP_PAD (1UL << 24)
#define STOP_SCE (1UL << 25)
#define STOP_BIT26 (1UL << 26)
#define STOP_OM (1UL << 27)
#define STOP_ESP (1UL << 28)
#define STOP_EM (1UL << 29)
#define STOP_SPL (1UL << 30)
#define STOP_PL (1UL << 31)
#define STOP_MASK (STOP_PAD | STOP_SCE | STOP_BIT26 | STOP_OM | STOP_ESP | STOP_EM | STOP_SPL | STOP_PL)
#define DISP_OFF (1UL << 19)
#define SC_AT (1UL << 3)
#define EMD_23 0x23
#define BGM_MAIN 0
#define BGM_SUB0 1
#define BGM_SUB1 2
#define BGM_STOP 2
#define BGM_CTR(ch, op) (((ch) << 28) | ((op) << 24))
#define SndBgmCtr(ch, op) bgmControl(BGM_CTR((ch), (op)))
#define FADE_BLEND_ADD 1
#define FADE_MASK_RGB 7
#define FADE_ATTR(slot, blend) (((blend) << 8) | (slot))
#define FadeSet(slot, blend, add, mask, pri) setFadeMode(FADE_ATTR((slot), (blend)), (add), (mask), (pri))
#define RGB(r, g, b) (((r) << 16) | ((g) << 8) | (b))
#define FadeAdjust(slot, level, r, g, b, rect) setFadeEntry((slot), (level), RGB((r), (g), (b)), (rect))
#define BgSetMode(mode, r, g, b) bgSetMode((mode), RGB((r), (g), (b)))
#define BG_MODE_CLEAR 2

void readDieDemoFile(void);
void initDieDemoBloodCamera(void);
void initDieDemoCamera(void);
void initEspWorkEntries(void);
void clearEspWorksExceptPersistent(void);
void setFadeMode(s32, s32, s32, s32);
s32 setFadeEntry(s32, s32, s32, void *);
void bgSetMode(s32, s32);
void TaskSleep(s32);
s32 padVibSet1(s32, s32, s32);
s32 padVibFadeSet(s32, s32, s32, s32);
void bgmControl(s32);

/**
 * Updates the death demo sequence: fades to white while advancing the death timer, then sets up the
 * death camera scene, hides room models, triggers the death presentation, and advances to the next
 * death-demo step.
 */
VOID dieDemoUpdate(VOID)
{
    register ULONG Ctr;
    register ULONG Ctr2;

    if ((USHORT)Diedemo.Free < 0x7FFF)
    {
        Diedemo.Ctr += Diedemo.Addpos;
        if (SysFlag(SYS_DIE_BLOOD))
        {
            Diedemo.Addpos += 24;
        }
        else
        {
            Diedemo.Addpos += 2;
        }

        Diedemo.Free2++;
        if (Diedemo.Free2 < 3)
        {
            G.Stop_flg |= STOP_MASK;
        }
        else
        {
            Diedemo.Free2 = 0;
            G.Stop_flg ^= (STOP_MASK & ~(STOP_PAD | STOP_SCE));
            SndBgmCtr(BGM_MAIN, BGM_STOP);
            SndBgmCtr(BGM_SUB0, BGM_STOP);
            SndBgmCtr(BGM_SUB1, BGM_STOP);
        }

        Diedemo.Free += Diedemo.Ctr;
        if ((USHORT)Diedemo.Free >= 0x7FFF)
        {
            Diedemo.Free = 32767;
            if (SysFlag(SYS_TIMER_EXPIRED))
            {
                if (StatFlag(STAT_VOICE_OVER))
                {
                    padVibSet1(1, 250, 0);
                    Diedemo.Ctr = 1;
                    Diedemo.Addpos = 0;
                    Diedemo.Free = 32766;
                }
                else
                {
                    padVibFadeSet(60, 250, 120, 0);
                }
            }
        }
        FadeSet(0, FADE_BLEND_ADD, 0, FADE_MASK_RGB, 3);
        FadeAdjust(0, Diedemo.Free, 255, 255, 255, 0);
    }
    else
    {
        Diedemo.Free2 = 0;
        G.Vib_stop_flg = 1;
        readDieDemoFile();
        G.Vib_stop_flg = 0;

        G.System_flg |= SYS_PSP_OFF;
        BgSetMode(BG_MODE_CLEAR, 0, 0, 0);
        if (SysFlag(SYS_TIMER_EXPIRED))
        {
            initEspWorkEntries();
        }
        else
        {
            clearEspWorksExceptPersistent();
        }

        G.Player.Be_flg |= SC_AT;
        Ctr = G.gCurrentRoom->nOmodel;
        Ctr2 = 0;
        while (Ctr2 < Ctr)
        {
            G.Ob_model[Ctr2].Be_flg |= DISP_OFF;
            Ctr2++;
        }

        if ((G.Player.pEnemy_ptr->Id == EMD_23) && (G.Ob_model[1].pSuper != (void *)gIdentityMatrix))
        {
            G.Ob_model[1].Be_flg &= ~DISP_OFF;
        }

        if (SysFlag(SYS_DIE_BLOOD))
        {
            initDieDemoBloodCamera();
        }
        else
        {
            initDieDemoCamera();
        }

        TaskSleep(1);
        Diedemo.Ctr = 0;

        Diedemo.Rno = (USHORT)(Diedemo.Rno + (SysFlag(SYS_DIE_BLOOD) ? 1 : 2));
        G.Stop_flg &= ~(STOP_MASK & ~(STOP_PAD | STOP_SCE));
        if ((Diedemo.Free2 & 1) == 0)
        {
            G.Stop_flg |= STOP_SPL;
        }
        else
        {
            G.Stop_flg |= STOP_PL;
        }
        FadeSet(0, FADE_BLEND_ADD, 62532, FADE_MASK_RGB, 3);
    }
}
