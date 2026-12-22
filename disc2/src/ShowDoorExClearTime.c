/* identical to func_80033D60 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */
s32 vblankTimer(s32 arg0);
typedef unsigned char UCHAR;
typedef signed char SCHAR;
typedef unsigned short USHORT;
typedef short SHORT;
typedef unsigned long int ULONG;
typedef long int LONG;
typedef int INT;
typedef unsigned int UINT;
typedef void VOID;

typedef struct { UCHAR pad[0x28]; } POLY_FT4;
typedef struct { LONG vx, vy, vz, pad; } VECTOR;

typedef struct DOOR_EX_LINE { SHORT X; SHORT Y; SHORT Idx; USHORT Cnt; } DOOR_EX_LINE;
typedef struct { UCHAR pad[0x20]; } RCUT;
typedef struct DOOR_EX {
    RCUT rcut;
    LONG dist;
    SHORT dir;
    USHORT dir_add;
    LONG dist_step;
    LONG py_add;
    LONG ry_add;
    LONG py;
    LONG ry;
    UCHAR cnt;
    UCHAR cnt_max;
    UCHAR rno;
    UCHAR flg;
    LONG cx;
    LONG cz;
    ULONG clear_time;
} DOOR_EX;
typedef struct DOOR_EX_MESS {
    UCHAR Time[0x15];
    UCHAR Push[0x12];
    UCHAR Line1a[0x1F];
    UCHAR Line1b[0x1E];
} DOOR_EX_MESS;
typedef struct DOOR_EX_LOGO { POLY_FT4 Ft4; SHORT Dx; SHORT Dy; } DOOR_EX_LOGO;
typedef struct SAVE_DATA {
    UCHAR pad0[0xBC];
    ULONG Game_play_time;
    ULONG Front_play_time;
    UCHAR pad1[0x444 - 0xC4];
    ULONG Zapping_flg[1];
} SAVE_DATA;
typedef struct GLOBAL {
    UCHAR pad0[0x211E];
    USHORT Padd1_trg;
    UCHAR pad1[0x23F4 - 0x2120];
    ULONG Game_time_offset;
    UCHAR pad2[0x398C - 0x23F8];
    ULONG System_flg;
    UCHAR pad3[0x8400 - 0x3990];
    SAVE_DATA SaveData;
} GLOBAL;

extern GLOBAL gGpuWork;
#define G gGpuWork
DOOR_EX g_doorWork;
#define Dworkext g_doorWork
UCHAR gDoorExBuf0[0x18];
UCHAR gDoorExBuf1[0x20];
UCHAR gDoorTransitionWork[0x2C];
DOOR_EX_LINE gDoorLines[1];
DOOR_EX_LINE D_800EAD40[1];
DOOR_EX_MESS gDoorExMessage;
#define Door_ex_buf0 gDoorExBuf0
#define Door_ex_buf1 gDoorExBuf1
#define Door_line0 gDoorLines
#define Door_line1 D_800EAD40
#define Door_ex_mess gDoorExMessage
#define Door_ex_mark_state (*(DOOR_EX_LOGO*)gDoorTransitionWork)

extern VOID doorExFt4Trans(POLY_FT4* pFt4);
#define Door_ex_ft4_trans doorExFt4Trans
extern VOID bgSetMode(ULONG Mode, ULONG Rgb);
#define Bg_set_mode bgSetMode
extern VOID fadeSet(USHORT Attr, INT Add, ULONG Mask, ULONG Pri);
#define Fade_set fadeSet
extern VOID soundEffect(ULONG bits, VECTOR* pVec);
#define Snd_se_stad soundEffect
extern VOID drawMessageText(ULONG Pos_x, ULONG Pos_y, UCHAR* pMess, ULONG Attr);
#define Mess_print drawMessageText
extern VOID taskSleep(ULONG Sleep_counter);
#define Task_sleep taskSleep
extern INT vblankTimer(INT mode);
#define VSync vblankTimer
extern VOID clearBitFlag(ULONG* p, ULONG x);
#define Flg_off clearBitFlag

#define RGB(r, g, b) ((r) | ((g) << 8) | ((b) << 16))
#define BgSetMode(mode, r, g, b) Bg_set_mode(mode, RGB(r, g, b))
#define FADE_ATTR(slot, blend) ((slot) | ((blend) << 8))
#define FadeSet(slot, blend, add, mask, pri) Fade_set(FADE_ATTR(slot, blend), add, mask, pri)
#define FADE_BLEND_SUB 2
#define FADE_MASK_RED 1
#define FADE_MASK_GREEN 2
#define FADE_MASK_BLUE 4
#define FADE_MASK_RGB (FADE_MASK_RED | FADE_MASK_GREEN | FADE_MASK_BLUE)
#define BG_MODE_ROOM 0
#define BG_MODE_NONE 1
#define MOJI_PROPORTIONAL (1 << 14)
#define SE_BANK_DOOR 0
#define SE_2D 0
#define SE_BANK(bank) ((bank) << 24)
#define SE_NO(no) ((no) << 16)
#define SE_STAD(bank, no, mode) (SE_BANK(bank) | SE_NO(no) | (mode))
#define SoundEffect(bank, no, mode, pVec) Snd_se_stad(SE_STAD(bank, no, mode), pVec)
#define SYS_DOOR (1UL << 25)
#define ZAPPING_EVENT_63 63

/**
 * Types out the door EX clear-time result screen, plays per-character sounds, waits for button press,
 * then restores game timing/state.
 */
VOID ShowDoorExClearTime(VOID)
{
    register ULONG Time;       // clear time, capped at 99:59:59
    register UCHAR* pM;        // Door_ex_mess.Time, the HH:MM:SS glyph template
    register SHORT Wait;       // delay between glyphs, then the prompt blink counter
    register SHORT i;          // loop index clearing the line buffers

    Wait = 16;
    // Cnt is a USHORT: Cnt - 1 compares as an int
    for (i = 0; i < Door_line0[0].Cnt - 1; i++)
    {
        Door_ex_buf0[i] = 0;
    }
    for (i = 0; i < Door_line1[0].Cnt - 1; i++)
    {
        Door_ex_buf1[i] = 0;
    }
    Door_ex_buf1[0] = 0xFE;
    Door_ex_buf0[0] = 0xFE;
    Time = Dworkext.clear_time;
    pM = Door_ex_mess.Time;
    if (Time > 0x14996C4)
    {
        Time = 0x14996C4;     // cap at 99:59:59
    }
    pM[0x0C] = pM[0x0E] = pM[0x0F] = pM[0x11] = pM[0x12] = 0xC;
    pM[0x0B] = Time / 0x20F580 + 0xC;
    pM[0x0C] += Time / 0x34BC0 - Time / 0x20F580 * 10;
    pM[0x0E] = Time % 0x34BC0 / 36000 + 0xC;
    pM[0x0F] += Time % 0x34BC0 / 3600 - Time % 0x34BC0 / 36000 * 10;
    pM[0x11] = Time % 3600 / 600 + 0xC;
    pM[0x12] += Time % 3600 / 60 - Time % 3600 / 600 * 10;
    while (1)
    {
        Door_ex_ft4_trans(&Door_ex_mark_state.Ft4);
        if (Door_line0[0].Cnt)
        {
            if (Wait == 0)
            {
                Door_ex_buf0[Door_line0[0].Idx] = Door_ex_mess.Time[Door_line0[0].Idx];
                if (Door_ex_buf0[Door_line0[0].Idx] == 0xFE)
                {
                    SoundEffect(SE_BANK_DOOR, 0x01, SE_2D, 0);
                    Wait = 6;
                }
                else
                {
                    Door_ex_buf0[Door_line0[0].Idx + 1] = 0xFE;
                    if (Door_ex_buf0[Door_line0[0].Idx] == 0)
                    {
                        SoundEffect(SE_BANK_DOOR, 0x02, SE_2D, 0);
                        Wait = 5;
                    }
                    else
                    {
                        SoundEffect(SE_BANK_DOOR, 0x00, SE_2D, 0);
                        Wait = 4;
                    }
                }
                Door_line0[0].Idx++;
                Door_line0[0].Cnt--;
            }
            else
            {
                Wait--;
            }
        }
        else
        {
            if (!(Dworkext.flg & 0x80))
            {
                BgSetMode(BG_MODE_ROOM, 0, 0, 0);
                // FadeSet takes an INT Add here (MAIN_TU_ALT_DECL): 65280 is -256 in its low 16 bits
                FadeSet(3, FADE_BLEND_SUB, 65280, FADE_MASK_RGB, 3);
                Dworkext.flg |= 0x80;
            }
            if (Door_line1[0].Cnt)
            {
                if (Wait == 0)
                {
                    if (Dworkext.flg & 0x1F)
                    {
                        Door_ex_buf1[Door_line1[0].Idx] = Door_ex_mess.Line1b[Door_line1[0].Idx];
                    }
                    else
                    {
                        Door_ex_buf1[Door_line1[0].Idx] = Door_ex_mess.Line1a[Door_line1[0].Idx];
                    }
                    if (Door_ex_buf1[Door_line1[0].Idx] == 0xFE)
                    {
                        SoundEffect(SE_BANK_DOOR, 0x01, SE_2D, 0);
                        Wait = 6;
                        Door_line1[0].Cnt = 1;
                    }
                    else
                    {
                        Door_ex_buf1[Door_line1[0].Idx + 1] = 0xFE;
                        if (Door_ex_buf1[Door_line1[0].Idx] == 0)
                        {
                            SoundEffect(SE_BANK_DOOR, 0x02, SE_2D, 0);
                            Wait = 5;
                        }
                        else
                        {
                            SoundEffect(SE_BANK_DOOR, 0x00, SE_2D, 0);
                            Wait = 4;
                        }
                    }
                    Door_line1[0].Idx++;
                    Door_line1[0].Cnt--;
                }
                else
                {
                    Wait--;
                }
            }
        }
        Mess_print(Door_line0[0].X, Door_line0[0].Y, Door_ex_buf0, MOJI_PROPORTIONAL);
        Mess_print(Door_line1[0].X, Door_line1[0].Y, Door_ex_buf1, MOJI_PROPORTIONAL);
        if (!Door_line0[0].Cnt && !Door_line1[0].Cnt)
        {
            if (!(++Wait & 0x10))
            {
                Mess_print(62, 185, Door_ex_mess.Push, MOJI_PROPORTIONAL);
            }
            if (G.Padd1_trg)
            {
                G.Game_time_offset = VSync(-1);
                G.SaveData.Front_play_time = G.SaveData.Game_play_time;
                break;
            }
        }
        Task_sleep(1);
    }
    G.System_flg &= ~SYS_DOOR;
    Flg_off(G.SaveData.Zapping_flg, ZAPPING_EVENT_63);
}

