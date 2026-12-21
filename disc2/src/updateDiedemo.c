/* adapted from similar verified C in updateDiedemo in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
typedef struct {
    u16 end_flg;
    u16 ViewR;
    s32 View_p[3];
    s32 View_r[3];
    u32 *pSp;
} RCUT;

typedef struct {
    s16 Radius;
    s16 P_radius;
    s16 Addpos;
    s16 Prad;
    s16 P_theta;
    s16 Mrad;
    s16 M_theta;
    s16 P_viewp;
    u16 Wait_ctr;
    s16 R_obj;
    s16 R_ptr;
    s16 Free;
} CUTINFO;

typedef struct {
    s16 Addpos;
    u16 Rno;
    s16 Ctr;
    s16 Free;
    RCUT Rcut;
    s32 Radius;
    s16 Theta;
    u16 Prad;
    s32 P_radius;
    u8 Free2;
    u8 S_trans_flg;
    u16 Daddpos;
    s16 Wait_ctr;
    u8 pad[2];
    CUTINFO *pCutinfo;
} DIEDEMO;

typedef struct {
    u8 nSprite;
    u8 nCut;
    u8 nOmodel;
} ROOM_WORK_MIN;

typedef struct {
    u8 pad[8];
    u8 Id;
} ENEMY_WORK_MIN;

typedef struct {
    u32 Be_flg;
    u8 pad[0x1B0];
    ENEMY_WORK_MIN *pEnemy_ptr;
} PLAYER_MIN;

typedef struct {
    u32 Be_flg;
    u8 pad[0x7C];
    void *pSuper;
    u8 pad2[0x1F8 - 0x84];
} OBJ_MODEL_WORK_MIN;

typedef struct {
    u8 pad0[0x213C];
    ROOM_WORK_MIN *pRoom;
    u8 pad1[0x398C - 0x2140];
    u32 System_flg;
    u8 pad2[0x39F0 - 0x3990];
    u32 Status_flg;
    u32 Stop_flg;
    u8 pad3[0x3A10 - 0x39F8];
    PLAYER_MIN Player;
    u8 pad4[0x413C - 0x3A10 - 0x1B8];
    OBJ_MODEL_WORK_MIN Ob_model[32];
    u8 pad5[0x82B9 - (0x413C + 0x3F00)];
    u8 Vib_stop_flg;
} GLOBAL_MIN;

extern GLOBAL_MIN gGpuWork;
#define G gGpuWork

extern DIEDEMO gDiedemoWork;
#define Diedemo gDiedemoWork
extern u8 gIdentityMatrix[];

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
#define FadeSet(slot, blend, add, mask, pri) fadeSet(FADE_ATTR((slot), (blend)), (add), (mask), (pri))
#define RGB(r, g, b) (((r) << 16) | ((g) << 8) | (b))
#define FadeAdjust(slot, level, r, g, b, rect) fadeAdjust((slot), (level), RGB((r), (g), (b)), (rect))
#define BgSetMode(mode, r, g, b) bgSetMode((mode), RGB((r), (g), (b)))
#define BG_MODE_CLEAR 2

void loadDiedemoFile(void);
void setupDiedemoCameraFromEnemy(void);
void setupDiedemoCameraDefault(void);
void clearAllEspWorks(void);
void clearEspWorksExceptPersistent(void);
void fadeSet(s32, s32, s32, s32);
s32 fadeAdjust(s32, s32, s32, void *);
void bgSetMode(s32, s32);
void taskSleep(s32);
s32 padVibSet1(s32, s32, s32);
s32 padVibFadeSet(s32, s32, s32, s32);
void bgmControl(s32);

/**
 * Advances the death-demo sequence. Fades the screen in after death, stops gameplay systems,
 * loads the appropriate DIEDxx.DIE camera/file data, then sets up the follow-up death camera
 * and restores the relevant stop flags before continuing the sequence.
 */
void updateDiedemo(void)
{
    register u32 Ctr;
    register u32 Ctr2;

    if ((u16)Diedemo.Free < 0x7FFF)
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
        if ((u16)Diedemo.Free >= 0x7FFF)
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
        loadDiedemoFile();
        G.Vib_stop_flg = 0;

        G.System_flg |= SYS_PSP_OFF;
        BgSetMode(BG_MODE_CLEAR, 0, 0, 0);
        if (SysFlag(SYS_TIMER_EXPIRED))
        {
            clearAllEspWorks();
        }
        else
        {
            clearEspWorksExceptPersistent();
        }

        G.Player.Be_flg |= SC_AT;
        Ctr = G.pRoom->nOmodel;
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
            setupDiedemoCameraFromEnemy();
        }
        else
        {
            setupDiedemoCameraDefault();
        }

        taskSleep(1);
        Diedemo.Ctr = 0;

        Diedemo.Rno = (u16)(Diedemo.Rno + (SysFlag(SYS_DIE_BLOOD) ? 1 : 2));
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
