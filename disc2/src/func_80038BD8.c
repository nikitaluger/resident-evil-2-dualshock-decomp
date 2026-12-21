/* identical to func_80038BBC in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (matched), with its names changed by decompdecomp */

typedef unsigned char UCHAR;
typedef signed char SCHAR;
typedef char CHAR;
typedef unsigned short USHORT;
typedef short SHORT;
typedef int INT;
typedef unsigned int UINT;
typedef long int LONG;
typedef unsigned long int ULONG;
typedef void VOID;

typedef struct { UCHAR Flg; UCHAR Pow; USHORT Delay; USHORT Time; SHORT Step; USHORT Pow_cur; } PAD_VIBRATION;

typedef struct { ULONG Pad_rmask; UCHAR Pad_wait_time; UCHAR Pad_repeat_time; UCHAR pad_mid[0x144-6]; UCHAR Padoff_stop_flg[4][2]; } MAIN2;
typedef struct { UCHAR Mess_flg; } MOJI2;
typedef struct { USHORT Pdemo_cnt; SHORT Pos_x; SHORT Pos_y; SHORT Pos_z; SHORT Cdir_y; USHORT Padd[900]; } PDEMO2;
typedef struct { UCHAR pad[0x20E]; UCHAR Key_idx; } SAVE_DATA_FAKE;
typedef struct GLOBAL {
    UCHAR pad0[0x20CC];
    UCHAR Padd_data[2][36];
    ULONG Padd;
    ULONG Padd_trg;
    USHORT Padd1;
    USHORT Padd1_trg;
    USHORT Padd2;
    USHORT Padd2_trg;
    ULONG Key;
    ULONG Key_trg;
    ULONG Key_old;
    UCHAR pad1[0x23F9 - 0x2130];
    UCHAR Sound_mode;
    UCHAR pad2[0x398C - 0x23FA];
    ULONG System_flg;
    UCHAR pad3[0x39F0 - 0x3990];
    ULONG Status_flg;
    ULONG Stop_flg;
    UCHAR pad4[0x804A - 0x39F8];
    USHORT Pdemo_cnt;
    UCHAR pad5[0x82B9 - 0x804C];
    UCHAR Vib_stop_flg;
    UCHAR pad6[0x82BC - 0x82BA];
    SAVE_DATA_FAKE SaveData;
} GLOBAL;

extern GLOBAL gGpuWork;
#define G gGpuWork
extern MAIN2 D_800DFBCC;
#define Main D_800DFBCC
extern MOJI2 gItemUseFlags;
#define Moji gItemUseFlags
extern PDEMO2 D_800DF37C;
#define demo_tbl0 D_800DF37C

extern UCHAR D_800E8944;
#define Pl_stk_in D_800E8944
extern UCHAR D_800E893C;
#define Pad_device_now D_800E893C
extern UCHAR D_800C3AF8;
#define Pad_type_old D_800C3AF8
extern UCHAR D_800E2A38;
#define Vib_ok_id D_800E2A38
extern UCHAR D_800D760C;
#define Ex_demo_skip D_800D760C
extern UCHAR D_800CBBD8[2];
#define Act_mtr_lv D_800CBBD8
extern UCHAR D_8009DB60[6];
#define Pad_act_align D_8009DB60
extern PAD_VIBRATION D_800EAA90[33];
#define Vib_stack0 D_800EAA90
extern PAD_VIBRATION gPadVibSlots[33];
#define Vib_stack1 gPadVibSlots
extern USHORT D_800A265C[3][16];
#define Key_type D_800A265C
extern CHAR D_800D7814;
#define Ana_mode D_800D7814
extern INT D_800A26BC;
#define Stp_bak D_800A26BC
extern UCHAR D_800A26C0;
#define Key_wait D_800A26C0

extern int PadGetState(int);
#define PadGetState PadGetState
extern int padInfoMode(int, int, int);
#define PadInfoMode padInfoMode
extern int func_8009609C(int, UCHAR*, int);
#define PadSetAct func_8009609C
extern int func_8009601C(int, UCHAR*);
#define PadSetActAlign func_8009601C
extern UCHAR updatePadVibration(PAD_VIBRATION*);
#define SetPadActData updatePadVibration

VOID func_80038BD8(VOID)
{

    ULONG Pad_new;             
    UINT Vib = Vib;            
    UINT State;                
    UCHAR Cnt;                 
    UCHAR Stk_x = Stk_x;       
    UCHAR Stk_y = Stk_y;       
    UCHAR Stk_act = Stk_act;   
    LONG Stk_div;              
    LONG Stk_div2;             
    UCHAR Pow0;                
    UCHAR Pow1;                

    register GLOBAL* pG = &G;    


    Pl_stk_in = 0;
    State = PadGetState(0);
    if (1  < State)
    {
        Pad_device_now = (CHAR)PadInfoMode(0, 1 , 0);
        Vib = PadInfoMode(0, 2 , 0);
        if (Pad_type_old != Pad_device_now)
        {
            Vib_ok_id = 0;
        }

         
        if (Pad_device_now == 4 )
        {
        }
        else if (Pad_device_now == 7 )
        {
            Stk_x = (G.Padd_data[0][ 6  ]) ;
            Stk_y = (G.Padd_data[0][ 7  ]) ;
        }
        else
        {
            goto pad_reset;
        }

        if (Vib_ok_id == 0)
        {
            PadSetAct(0, Act_mtr_lv, 2);
            if (State == 2 )
            {
                Vib_ok_id = 1;
            }
            else if ((State == 6 ) &&(PadSetActAlign(0, Pad_act_align) != 0))
            {
                Vib_ok_id = 2;
            }
        }
        goto pad_accepted;
    }

pad_reset:
    ((G.Padd_data[0][ 3  ])  = 0xFF , (G.Padd_data[0][ 2  ])  = 0xFF , (G.Padd_data[1][ 3  ])  = 0xFF , (G.Padd_data[1][ 2  ])  = 0xFF ) ;
    Vib_ok_id = 0;
    Pad_device_now = 0 ;
pad_accepted:
    Pad_type_old = Pad_device_now;





    if ((Vib & 0xFF) != 0)
    {
        if (pG->Vib_stop_flg == 0)
        {
             
            Act_mtr_lv[0] = Act_mtr_lv[1] = 0;
            if ((! (Moji.Mess_flg & ( (1 << 7)  ))  || (G.Status_flg & ( (1UL << 4)  )) ) && ! (G.System_flg & ( (1UL << 13)  )) )
            {
                Act_mtr_lv[0] = SetPadActData(Vib_stack0);
                Act_mtr_lv[1] = SetPadActData(Vib_stack1);
            }
        }
    }
    else
    {
        if (pG->Vib_stop_flg == 0)
        {
            Act_mtr_lv[0] = Act_mtr_lv[1] = 0;
            if ((! (Moji.Mess_flg & ( (1 << 7)  ))  || (G.Status_flg & ( (1UL << 4)  )) ) && ! (G.System_flg & ( (1UL << 13)  )) )
            {
                Pow0 = SetPadActData(Vib_stack0);
                Pow1 = SetPadActData(Vib_stack1);
                if ((Pow0 != 0) || (Pow1 != 0))
                {
                    Act_mtr_lv[0] = 64;
                    Act_mtr_lv[1] = 0xFF;
                }
            }
        }
    }


    if ((G.Sound_mode & (1UL << 7 ) ) != 0)
    {
        Act_mtr_lv[1] = 0;
        Act_mtr_lv[0] = 0;
    }

    G.Padd_trg = G.Padd;

    if (! (G.System_flg & ( (1UL << 13)  )) )
    {
        Pad_new = (~((UINT)(G.Padd_data[0][ 3  ])  | ((UINT)(G.Padd_data[1][ 2  ])  * 0x1000000 + (UINT)(G.Padd_data[1][ 3  ])  * 0x10000 + (UINT)(G.Padd_data[0][ 2  ])  * 0x100))) ;
        goto padd_store;
    }
    else
    {
        G.Padd = (~((UINT)(G.Padd_data[0][ 3  ])  | ((UINT)(G.Padd_data[1][ 2  ])  * 0x1000000 + (UINT)(G.Padd_data[1][ 3  ])  * 0x10000 + (UINT)(G.Padd_data[0][ 2  ])  * 0x100))) ;
        if ((((G.Padd_trg ^ G.Padd) & G.Padd & (0x0800  | 0x0400 )) != 0) || ((UINT)G.Pdemo_cnt >= (UINT)demo_tbl0 .Pdemo_cnt))
        {
            if (Ex_demo_skip == 0)
            {
                if ((G.System_flg & ( (1UL << 30)  )) )
                {
                    if (G.Pdemo_cnt < demo_tbl0 .Pdemo_cnt)
                    {
                        (Main.Padoff_stop_flg[1][1])  = 1 ;
                    }
                    G.Padd = 0;
                    G.Pdemo_cnt = demo_tbl0 .Pdemo_cnt + 1;
                }
                else
                {
                    G.System_flg |= (1UL << 12) ;
                }
            }
        }
        else
        {
            if ((G.System_flg & ( (1UL << 30)  )) )
            {
                Pad_new = demo_tbl0 .Padd[G.Pdemo_cnt++];
padd_store:
                G.Padd = Pad_new;
            }
        }
    }

    if (! (G.System_flg & ( (1UL << 13)  )) )
    {
        if ((G.Padd & ( 0x8000  | 0x2000  )) )
        {
            Pl_stk_in = 1;
        }

        if (Pad_device_now == 7 )
        {
            Ana_mode = 0;
            Stk_act = 0;

            if (Stk_y < 0x30)
            {
                G.Padd |= 0x1000 ;
            }
            if (0xD0 < Stk_y)
            {
                G.Padd |= 0x4000 ;
            }

            if (Stk_x < 0x50)
            {
                if (Stk_x != 0)
                {
                    Stk_x = 0x50 - Stk_x;
                    Stk_div = Stk_x;
                    Ana_mode = Stk_div / 8;
                }
                else
                {
                    Ana_mode = 10;
                }
                Stk_act |= 1;
                G.Padd |= 0x8000 ;
            }

            if (0xB0 < Stk_x)
            {
                if (Stk_x < 0xFF)
                {
                    Stk_x += 0x50;
                    Stk_div2 = Stk_x;
                    Ana_mode = Stk_div2 / 8;
                }
                else
                {
                    Ana_mode = 10;
                }
                Stk_act |= 1;
                G.Padd |= 0x2000 ;
            }

            if ((G.Padd & ( 0x0400  )) )
            {
                G.Padd |= 0x0800 ;
            }
        }
    }
    else
    {
        Pl_stk_in = 1;
    }

    G.Key_old = G.Key;
    G.Key = 0;
    Cnt = 0x10;
    do
    {
        Cnt--;
        if ((G.Padd & ( Key_type[G.SaveData.Key_idx][Cnt] )) )
        {
            G.Key |= 1 << Cnt;
        }
    } while (Cnt != 0);

    if ((G.Stop_flg & ( (1UL << 24)  )) )
    {
        Stp_bak = G.Stop_flg;
        G.Key &= (0x0400  | 0x0800  | 0x1000  | 0x2000 );
    }
    else
    {
        if ((Stp_bak & (1UL << 24) ) != 0)
        {
            Stp_bak = 0;
            G.Key_old = G.Key;
        }
    }

     
     
    if (! (G.System_flg & ( (1UL << 13)  ))  && (Pad_device_now == 7 ))
    {
        if (Stk_act != 0)
        {
            if (Stk_x != 0xFF)
            {
                G.Padd &= ~0x2000 ;
                G.Padd_trg &= ~0x2000 ;
            }
            if (Stk_x != 0)
            {
                G.Padd &= ~0x8000 ;
                G.Padd_trg &= ~0x8000 ;
            }
        }
        else
        {
            if ((G.Key & (0x0002  | 0x0008 )) != 0)
            {
                Ana_mode = 10;
            }
        }
    }

    if (*(SCHAR*)&Pl_stk_in != 0)    
    {
        Ana_mode = 10;
    }

    G.Padd_trg = (G.Padd_trg ^ G.Padd) & G.Padd;
    G.Key_trg = (G.Key_old ^ G.Key) & G.Key;
    G.Padd2 = (USHORT)(G.Padd >> 0x10);
    G.Padd1_trg = (USHORT)G.Padd_trg;
    G.Padd1 = (USHORT)G.Padd;
    G.Padd2_trg = (USHORT)(G.Padd_trg >> 0x10);

    if ((G.Padd_trg & ( Main.Pad_rmask )) )
    {
        Key_wait = Main.Pad_wait_time;
    }
    else if (Key_wait != 0)
    {
        if ((G.Padd & ( Main.Pad_rmask )) )
        {
            Key_wait--;
        }
        G.System_flg &= ~(1UL << 31) ;
        return;
    }
    else
    {
        Key_wait = Main.Pad_repeat_time;
    }
    G.System_flg |= (1UL << 31) ;
}

