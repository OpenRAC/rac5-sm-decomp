/* RAC5 role
 * Symbol: func_189A28
 * Name: UpdateIntroMovie
 * Kind: descriptive
 * Subsystem: Movies / Playback
 * Confidence: high
 * Behavior: Requests the intro movie once and stops the sound thread. Counts down from
 *   16.667 by one each later update, then restarts sound and removes the object.
 * Evidence: The IntroMovie callback increments the start flag after func_026D70.
 *   SND_StartSoundThread runs on the seventeenth countdown update.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x18ADB8
 */
typedef void (*MovieCompletion)(void *context);

/* LEVEL_07:0x18ADB8 -- timer step of an object: the first update starts the effect (request code, sound thread stop, counter, 20.0004 second timer), later updates count down by one and restart the sound and the object's action at zero. */
typedef struct Obj {
    char pad0[0x45];
    unsigned char b45;
    unsigned char b46;
    char pad47[0x29];
    float timer;
} Obj;

extern void func_026D70(int a0, int a1, MovieCompletion completion, MovieCompletion secondary,
                        void *context, int a5, int a6);
extern void SND_StopSoundThread__Fv(void);
extern void SND_StartSoundThread__Fv(void);
extern void func_07E7F0(Obj *o, int mode);

void func_189A28(Obj *o)
{
    if (o->b46 == 0) {
        func_026D70(o->b45, 0, 0, 0, 0, -1, 1);
        SND_StopSoundThread__Fv();
        o->b46 = o->b46 + 1;
        o->timer = 16.667f;
    } else {
        o->timer = o->timer - 1.0f;
        if (o->timer <= 0.0f) {
            SND_StartSoundThread__Fv();
            func_07E7F0(o, 1);
        }
    }
}
