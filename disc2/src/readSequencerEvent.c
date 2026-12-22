/* identical to func_8007E474 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
s32 seqReadDeltaTime(s32 arg0, s16 arg1);
struct SeqStruct
{
    unsigned char* read_ptr;
    unsigned char* seq_start;
    unsigned char* next_ptr;
    unsigned char* loop_start;
    unsigned char* seq_end;
    unsigned char play_mode;
    unsigned char pad15;
    unsigned char running_status;
    unsigned char channel;
    unsigned char pad18[4];
    unsigned char unk1C;
    unsigned char pad1D[3];
    unsigned char repeat_count;
    unsigned char repeat_cur;
    unsigned char next_seq;
    unsigned char next_sep;
    unsigned char pad24[0x2C];
    short unk50;
    short tick_count;
    short tick_len;
    unsigned char pad56[0x32];
    long unk88;
    long pad8C;
    long delta_time;
    long pad94;
    unsigned long flags;
    unsigned char pad9C[0x14];
};

struct SsFCALLt
{
    void (*noteon)(short, short, unsigned char, unsigned char);
    void (*programchange)(short, short, unsigned char);
    void (*pitchbend)(short, short);
    void (*metaevent)(short, short, unsigned char);
    void (*control)(short, short, unsigned char);
};

extern struct SsFCALLt gSsCallbackTable;
#define SsFCALL gSsCallbackTable
extern struct SeqStruct* gSeqTrackWork[32];
#define _ss_score gSeqTrackWork

void seqRepeatTrack(short, short, unsigned char);

/**
 * Reads the next sequencer event for a score channel, dispatches note/control/program/pitch/meta
 * callbacks via SsFCALL, updates delta time and running status, and returns end-of-track status.
 */
int readSequencerEvent(short seq, short sep)
{
    unsigned char status;
    unsigned char note;
    unsigned char vel;
    unsigned char metaType;
    int result;
    struct SeqStruct* sc = &_ss_score[seq][sep];
    unsigned char* p = sc->read_ptr;

    sc->read_ptr = p + 1;
    status = *p;
    result = 0;
    if ((_ss_score[seq][sep].flags & 0x401) == 0x401)
    {
        if (sc->read_ptr == sc->seq_end + 1)
        {
            seqRepeatTrack(seq, sep, sc->seq_end[1]);
            return -1;
        }
    }

    if (status & 0x80)
    {
        sc->channel = status & 0xF;
        switch (status & 0xF0)
        {
        case 0x90:
            sc->running_status = 0x90;
            note = *sc->read_ptr++;
            vel = *sc->read_ptr++;
            sc->delta_time = seqReadDeltaTime(seq, sep);
            SsFCALL.noteon(seq, sep, note, vel);
            break;
        case 0xB0:
            sc->running_status = 0xB0;
            SsFCALL.control(seq, sep, *sc->read_ptr++);
            break;
        case 0xC0:
            sc->running_status = 0xC0;
            SsFCALL.programchange(seq, sep, *sc->read_ptr++);
            break;
        case 0xE0:
            sc->running_status = 0xE0;
            sc->read_ptr++;
            SsFCALL.pitchbend(seq, sep);
            break;
        case 0xF0:
            sc->running_status = 0xFF;
            metaType = *sc->read_ptr++;
            if (metaType == 0x2F)
            {
                result = 1;
                seqRepeatTrack(seq, sep, 0x2F);
            }
            else
            {
                SsFCALL.metaevent(seq, sep, metaType);
            }
            break;
        }
    }
    else
    {
        switch (sc->running_status)
        {
        case 0x90:
            vel = *sc->read_ptr++;
            sc->delta_time = seqReadDeltaTime(seq, sep);
            SsFCALL.noteon(seq, sep, status, vel);
            break;
        case 0xB0:
            SsFCALL.control(seq, sep, status);
            break;
        case 0xC0:
            SsFCALL.programchange(seq, sep, status);
            break;
        case 0xE0:
            SsFCALL.pitchbend(seq, sep);
            break;
        case 0xFF:
            if (status == 0x2F)
            {
                result = 1;
                seqRepeatTrack(seq, sep, 0x2F);
            }
            else
            {
                SsFCALL.metaevent(seq, sep, status);
            }
            break;
        }
    }
    return result;
}
