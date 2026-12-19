/* identical to func_8007D3E8 in Resident Evil 2 - Dual Shock Ver. (USA) (Disc 1) (local match library) (matched), with its names changed by decompdecomp */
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
extern struct SndSeqTickEnv D_800AB9E4;
#define _snd_seq_tick_env D_800AB9E4
#define SS_NOTICK0 0
#define SS_TICKVSYNC 5
#define SS_TICK120 3
#define SS_TICK240 2
extern void func_8009575C(void);
extern void func_8009576C(void);
extern void func_800860CC(void *);
extern void func_80095954(s32);
extern void func_8009581C(s32, s32, s32);
extern s32 func_8008606C(s32, s32);
extern void func_8007D648(void);
extern void func_8007D688(void);
#define EnterCriticalSection func_8009575C
#define ExitCriticalSection func_8009576C
#define VSyncCallback func_800860CC
#define ResetRCnt func_80095954
#define SetRCnt func_8009581C
#define InterruptCallback func_8008606C
#define _SsTrapIntrVSync func_8007D648
#define _SsSeqCalledTbyT_1per2 func_8007D688
void func_8007D3A0(int use_vsync) {
    unsigned short rcnt_target;
    int wait;
    int rcnt_spec;
    u8 alarm_tick;
    void (*cb)(void);
    void (*prevCb)(void);

    struct SndSeqTickEnv* env = &_snd_seq_tick_env;

    wait = 999;
    do {
        wait--;
    } while (wait >= 0);
    _snd_seq_tick_env.vsync_tick = 0;
    _snd_seq_tick_env.alarm_tick = 6;
    _snd_seq_tick_env.unk11 = 0;
    _snd_seq_tick_env.vsync_cb = 0;
    rcnt_spec = 0xF2000002;
    rcnt_target = 17640;
    switch (_snd_seq_tick_env.tick_mode) {
    case SS_NOTICK0:
        _snd_seq_tick_env.alarm_tick = 127;
        return;
    case SS_TICKVSYNC:
        _snd_seq_tick_env.alarm_tick = 0;
        if (use_vsync == 0) {
            _snd_seq_tick_env.vsync_tick = 1;
        } else {
            rcnt_spec = 0xF2000003;
            rcnt_target = 1;
        }
        break;
    case SS_TICK120:
        rcnt_target = 35280;
        break;
    case SS_TICK240:
        break;
    default:
        if (_snd_seq_tick_env.manual_tick) {
            return;
        }
        if (_snd_seq_tick_env.tick_mode < 70) {
            rcnt_target = 2116800 / _snd_seq_tick_env.tick_mode;
            _snd_seq_tick_env.unk11++;
        } else {
            rcnt_target = 4233600 / _snd_seq_tick_env.tick_mode;
        }
        break;
    }

    if (_snd_seq_tick_env.vsync_tick) {
        EnterCriticalSection();
        VSyncCallback(_snd_seq_tick_env.tick_cb);
    } else {
        EnterCriticalSection();
        ResetRCnt(rcnt_spec);
        SetRCnt(rcnt_spec, rcnt_target, 0x1000);
        alarm_tick = _snd_seq_tick_env.alarm_tick;
        if (alarm_tick == 0) {
            prevCb = InterruptCallback(0, 0);
            cb = _SsTrapIntrVSync;
            alarm_tick = _snd_seq_tick_env.alarm_tick;
            _snd_seq_tick_env.vsync_cb = prevCb;
        } else {
            cb = _SsSeqCalledTbyT_1per2;
            if (_snd_seq_tick_env.unk11 == 0) {
                cb = _snd_seq_tick_env.tick_cb;
            }
        }
        InterruptCallback(alarm_tick, cb);
    }
    ExitCriticalSection();
}
