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

extern struct SsFCALLt gSsFCALL;
#define SsFCALL gSsFCALL
extern struct SeqStruct* gSeqChannelTable[32];
#define _ss_score gSeqChannelTable

void handleSeqMetaEvent(short, short, unsigned char);

/**
 * Reads the next MIDI/sequencer event for a sequence channel, dispatches
 * note/control/program/pitch/meta callbacks, and returns end-of-track status.
 */
int readSeqEvent(short seq, short sep)
{
    unsigned char status;
    unsigned char data;
    unsigned char vel;
    unsigned char meta;
    int ret;
    struct SeqStruct* seqCh = &_ss_score[seq][sep];
    unsigned char* eventPtr = seqCh->read_ptr;

    seqCh->read_ptr = eventPtr + 1;
    status = *eventPtr;
    ret = 0;
    if ((_ss_score[seq][sep].flags & 0x401) == 0x401)
    {
        if (seqCh->read_ptr == seqCh->seq_end + 1)
        {
            handleSeqMetaEvent(seq, sep, seqCh->seq_end[1]);
            return -1;
        }
    }

    if (status & 0x80)
    {
        seqCh->channel = status & 0xF;
        switch (status & 0xF0)
        {
        case 0x90:
            seqCh->running_status = 0x90;
            data = *seqCh->read_ptr++;
            vel = *seqCh->read_ptr++;
            seqCh->delta_time = readSeqDeltaTime(seq, sep);
            SsFCALL.noteon(seq, sep, data, vel);
            break;
        case 0xB0:
            seqCh->running_status = 0xB0;
            SsFCALL.control(seq, sep, *seqCh->read_ptr++);
            break;
        case 0xC0:
            seqCh->running_status = 0xC0;
            SsFCALL.programchange(seq, sep, *seqCh->read_ptr++);
            break;
        case 0xE0:
            seqCh->running_status = 0xE0;
            seqCh->read_ptr++;
            SsFCALL.pitchbend(seq, sep);
            break;
        case 0xF0:
            seqCh->running_status = 0xFF;
            meta = *seqCh->read_ptr++;
            if (meta == 0x2F)
            {
                ret = 1;
                handleSeqMetaEvent(seq, sep, 0x2F);
            }
            else
            {
                SsFCALL.metaevent(seq, sep, meta);
            }
            break;
        }
    }
    else
    {
        switch (seqCh->running_status)
        {
        case 0x90:
            vel = *seqCh->read_ptr++;
            seqCh->delta_time = readSeqDeltaTime(seq, sep);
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
                ret = 1;
                handleSeqMetaEvent(seq, sep, 0x2F);
            }
            else
            {
                SsFCALL.metaevent(seq, sep, status);
            }
            break;
        }
    }
    return ret;
}
