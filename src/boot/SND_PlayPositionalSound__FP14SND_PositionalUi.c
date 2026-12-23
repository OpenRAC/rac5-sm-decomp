/* RAC5 role
 * Symbol: SND_PlayPositionalSound__FP14SND_PositionalUi
 * Name: SND_PlayPositionalSound
 * Kind: recovered
 * Subsystem: Sound / Positional sounds
 * Confidence: high
 * Behavior: Starts the sound of a positional sound record. Refuses a null
 *   record or a record without a sound. A sound that would start again before
 *   its shortest interval is over, 0.1 seconds when none is set, is not played
 *   and its record is given back. Otherwise computes volume, pan and pitch,
 *   starts the sound and notes the time. Returns the sound handle, or 0.
 * Evidence: The boot symbol table names this address. func_01E92FC0 gives
 *   volume and pan, func_1E92F40 the pitch and func_1E92AB0 releases a record.
 *   snd_PlaySoundVolPanPMPB_CB starts the sound; its callback func_1E92D78
 *   receives the record and stores the handle. The time argument counts 30
 *   steps for each second.
 * Scope: SCUS_976.15, BOOT 0x01E91A30, one placement
 */

/* USA boot 0x01E91A30, 392 bytes. */
typedef struct {
    char _pad00[0x0C];
    int field_0C;
    char _pad10[0x04];
    float field_14;
    char _pad18[0x08];
    float field_20;
    float field_24;
    float field_28;
    int field_2C;
} GDE_Sound;

typedef struct SND_Positional {
    int state;
    GDE_Sound *sound;
    unsigned int soundID;
    char _pad0C[0x04];
    struct SND_Positional **link;
    char _pad14[0x4C];
} SND_Positional;

extern void func_1E92AB0(SND_Positional *p);
extern void func_01E92FC0(SND_Positional *p, int *out0, int *out1);
extern int func_1E92F40(float pitch);
extern void func_1E92D78(int result, long data);
extern void snd_PlaySoundVolPanPMPB_CB(int sound, int volume, int pan, int pitch,
                                       int pitchMod, int pitchBend, int callback,
                                       int argument);

int SND_PlayPositionalSound__FP14SND_PositionalUi(SND_Positional *p, unsigned int time) {
    GDE_Sound *sound;
    float t;
    float tol;
    int a;
    int b;
    int id;
    int vol;
    int pitch;

    if (p == 0) {
        return 0;
    }
    sound = p->sound;
    if (sound == 0) {
        return 0;
    }
    t = (float)time * (1.0f / 30.0f);
    tol = sound->field_28;
    if (tol == 0.0f) {
        tol = 0.1f;
    }
    if (t > 0.001f && tol >= 0.0f && t - sound->field_24 < tol) {
        if (p->link != 0) {
            *p->link = 0;
            p->link = 0;
        }
        func_1E92AB0(p);
        return 0;
    }
    id = p->sound->field_0C;
    vol = p->sound->field_2C;
    a = 0;
    b = 0;
    func_01E92FC0(p, &a, &b);
    pitch = func_1E92F40(sound->field_20);
    p->soundID = 0xFFFFFFFFu;
    snd_PlaySoundVolPanPMPB_CB(id, vol, a, b, pitch, 0,
                               (int)func_1E92D78, (int)p);
    p->state = 2;
    sound->field_24 = t;
    return p->soundID;
}
