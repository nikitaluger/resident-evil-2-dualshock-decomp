typedef unsigned char UCHAR;
typedef signed char SCHAR;
typedef unsigned short USHORT;
typedef short SHORT;
typedef unsigned long int ULONG;
typedef long int LONG;
typedef int INT;
typedef char CHAR;
#define VOID void
#define SE_3D_NO_LOS 2

typedef struct { LONG vx, vy, vz, pad; } VECTOR;
typedef struct { USHORT left; USHORT right; } SndVolume;
typedef struct REQUEST
{
    CHAR Be_flg;
    CHAR SENo;
    UCHAR Unk_02[2];
    SHORT Vid;
    SHORT Pno;
    SHORT Tno;
    SHORT Not;
    SHORT Fin;
    SHORT Vol;
    SHORT Vor;
    SHORT flg_3D;
    LONG Pos_x;
    LONG Pos_y;
    LONG Pos_z;
} REQUEST;
typedef struct SEENTRY
{
    UCHAR Pri;
    UCHAR Vch;
} SEENTRY;
typedef struct { ULONG dummy[0x10]; } SpuVoiceAttr;

extern REQUEST gSpuVoiceTable[24];
extern SEENTRY gSePriorityTable[24];
extern SndVolume gSePanVol;
extern UCHAR Volume_Se;
#define Entory gSpuVoiceTable
#define Se_pri gSePriorityTable
#define Pan_vol gSePanVol
#define Volume_Se Volume_Se

void updateBgmFadeState(VOID);
void Snd_se_3D(VECTOR*, INT);
INT spuGetVoiceState(INT);
void svmKeyOn(SHORT, SHORT, SHORT, SHORT, SHORT, SHORT, SHORT);
void svmKeyOnVoice(UCHAR, SHORT, SHORT, SHORT, SHORT, SHORT, SHORT, SHORT);
void spuCheckVoice(UCHAR, SHORT*, SHORT*);
void svmSetVoiceVolumeReg(UCHAR, SHORT, SHORT);

/**
 * Services the 24 sound-effect request slots each frame: applies 3D panning and master volume, starts
 * voices through svmKeyOn/svmKeyOnVoice, releases finished voices, and clears slot priorities when a
 * voice is done or inactive.
 */
VOID updateSeRequests(VOID)
{
    register ULONG cnt;
    register REQUEST* pReq;
    register LONG voiceStatus;
    SpuVoiceAttr Attr;
    SHORT Vol_l;
    SHORT Vol_r;

    cnt = 24;
    pReq = &Entory[cnt];
    do
    {
        pReq--;
        cnt--;
        if (pReq->Be_flg)
        {
            if (pReq->flg_3D)
            {
                Snd_se_3D((VECTOR*)&pReq->Pos_x, pReq->flg_3D);
                if (*(LONG*)&pReq->Vid == 1)
                {
                    Pan_vol.left += 10;
                    if (Pan_vol.left > 0x7F)
                    {
                        Pan_vol.left = 0x7F;
                    }
                    Pan_vol.right += 10;
                    if (Pan_vol.right > 0x7F)
                    {
                        Pan_vol.right = 0x7F;
                    }
                }
            }
            else
            {
                Pan_vol.left = pReq->Vol;
                Pan_vol.right = pReq->Vor;
            }
            if (Volume_Se)
            {
                Pan_vol.left = Pan_vol.left * Volume_Se / 100;
                Pan_vol.right = Pan_vol.right * Volume_Se / 100;
                if (Se_pri[cnt].Vch < 0x10)
                {
                    svmKeyOn(pReq->Vid, pReq->Pno, pReq->Tno, pReq->Not, pReq->Fin, Pan_vol.left, Pan_vol.right);
                    pReq->Be_flg = 0;
                }
                else if (pReq->Vid == 2 && pReq->SENo == 0)
                {
                    spuCheckVoice(Se_pri[cnt].Vch, &Vol_l, &Vol_r);
                    Vol_l = Vol_l * 90 / 100;
                    Vol_r = Vol_r * 90 / 100;
                    svmSetVoiceVolumeReg(Se_pri[cnt].Vch, Vol_l, Vol_r);
                    if (++pReq->Be_flg == 16)
                    {
                        pReq->Be_flg = 0;
                    }
                    Se_pri[cnt].Pri = 0;
                }
                else
                {
                    svmKeyOnVoice(Se_pri[cnt].Vch, pReq->Vid, pReq->Pno, pReq->Tno, pReq->Not, pReq->Fin, Pan_vol.left, Pan_vol.right);
                    pReq->Be_flg = 0;
                }
            }
            else
            {
                pReq->Be_flg = 0;
            }
        }
        if (cnt < 0x16)
        {
            Se_pri[cnt].Pri = 0;
        }
        else
        {
            voiceStatus = spuGetVoiceState(1 << cnt);
            if (voiceStatus == 3 || voiceStatus == 0)
            {
                Se_pri[cnt].Pri = 0;
            }
        }
    } while (cnt);
    updateBgmFadeState();
}
