typedef unsigned char u_char;
struct SndSeqTickEnv {
    s32 tick_mode;
    s32 manual_tick;
    void (*tick_cb)(void);
    void (*vsync_cb)();
    u8 vsync_tick;
    u8 unk11;
    u8 alarm_tick;
    u8 pad;
    int unk14;
};
extern struct SndSeqTickEnv gSeqTickMode;
#define _snd_seq_tick_env gSeqTickMode
#define SS_NOTICK0 0
#define SS_TICKVSYNC 5
#define SS_TICK120 3
#define SS_TICK240 2
extern void EnterCriticalSection(void);
extern void ExitCriticalSection(void);
extern void ssVsyncCallback(void *);
extern void resetRcntChannel(s32);
extern void SetRCnt(s32, s32, s32);
extern s32 InterruptCallback(s32, s32);
extern void seqTick(void);
extern void seqTickHalfRate(void);
#define EnterCriticalSection EnterCriticalSection
#define ExitCriticalSection ExitCriticalSection
#define ssVsyncCallback ssVsyncCallback
#define ResetRCnt resetRcntChannel
#define SetRCnt SetRCnt
#define InterruptCallback InterruptCallback
#define _SsTrapIntrVSync seqTick
#define _SsSeqCalledTbyT_1per2 seqTickHalfRate

/**
 * Configures the sequencer tick source (VSYNC or RCNT alarm) and installs the
 * appropriate tick callback based on the current sequencer tick mode.
 */
void setupSeqTickTimer(int useVsync) {
    unsigned short rcntTarget;
    int delay;
    int rcntSpec;
    u8 alarmTick;
    void (*cb)(void);
    void (*prevCallback)(void);

    struct SndSeqTickEnv* env = &_snd_seq_tick_env;

    delay = 999;
    do {
        delay--;
    } while (delay >= 0);
    _snd_seq_tick_env.vsync_tick = 0;
    _snd_seq_tick_env.alarm_tick = 6;
    _snd_seq_tick_env.unk11 = 0;
    _snd_seq_tick_env.vsync_cb = 0;
    rcntSpec = 0xF2000002;
    rcntTarget = 17640;
    switch (_snd_seq_tick_env.tick_mode) {
    case SS_NOTICK0:
        _snd_seq_tick_env.alarm_tick = 127;
        return;
    case SS_TICKVSYNC:
        _snd_seq_tick_env.alarm_tick = 0;
        if (useVsync == 0) {
            _snd_seq_tick_env.vsync_tick = 1;
        } else {
            rcntSpec = 0xF2000003;
            rcntTarget = 1;
        }
        break;
    case SS_TICK120:
        rcntTarget = 35280;
        break;
    case SS_TICK240:
        break;
    default:
        if (_snd_seq_tick_env.manual_tick) {
            return;
        }
        if (_snd_seq_tick_env.tick_mode < 70) {
            rcntTarget = 2116800 / _snd_seq_tick_env.tick_mode;
            _snd_seq_tick_env.unk11++;
        } else {
            rcntTarget = 4233600 / _snd_seq_tick_env.tick_mode;
        }
        break;
    }

    if (_snd_seq_tick_env.vsync_tick) {
        EnterCriticalSection();
        ssVsyncCallback(_snd_seq_tick_env.tick_cb);
    } else {
        EnterCriticalSection();
        ResetRCnt(rcntSpec);
        SetRCnt(rcntSpec, rcntTarget, 0x1000);
        alarmTick = _snd_seq_tick_env.alarm_tick;
        if (alarmTick == 0) {
            prevCallback = InterruptCallback(0, 0);
            cb = _SsTrapIntrVSync;
            alarmTick = _snd_seq_tick_env.alarm_tick;
            _snd_seq_tick_env.vsync_cb = prevCallback;
        } else {
            cb = _SsSeqCalledTbyT_1per2;
            if (_snd_seq_tick_env.unk11 == 0) {
                cb = _snd_seq_tick_env.tick_cb;
            }
        }
        InterruptCallback(alarmTick, cb);
    }
    ExitCriticalSection();
}
