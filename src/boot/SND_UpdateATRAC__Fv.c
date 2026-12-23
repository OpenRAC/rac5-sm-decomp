/* RAC5 role
 * Symbol: SND_UpdateATRAC__Fv
 * Name: SND_UpdateATRAC
 * Kind: recovered
 * Subsystem: Sound / Streamed music
 * Confidence: high
 * Behavior: Updates the two instances of streamed music once per frame. For
 *   each playing instance with a valid sound it asks the driver once whether
 *   the sound still plays, carries out a pending stop or a pause request, and
 *   advances an active volume fade by one thirtieth of a second. A finished
 *   fade can request a stop.
 * Evidence: The boot symbol table names this address.
 *   SND_IsATRACPlaying__FP13ATRACInstance tests the instance, func_1E92E60 is
 *   the callback that receives the answer and the instance, and
 *   snd_SetSoundVolPan gets the new volume, limited to 0 to 1 and scaled by
 *   1024. The field names are descriptive.
 * Scope: SCUS_976.15, BOOT 0x01E92278, one placement
 */

/* USA boot 0x01E92278, 512 bytes. */
typedef struct {
    char _pad00[0x54];
    float fadeStart;
    float fadeEnd;
    float fadeTime;
    float fadeDuration;
    int field64;
    float volume;
    char _pad6C[4];
    unsigned int sound;
    int callbackPending;
    unsigned char pauseState;
    unsigned char pauseRequest;
    unsigned char stopRequest;
    unsigned char stopAfterFade;
} ATRACInstance;

extern ATRACInstance g_AtracInstances[];
extern int SND_IsATRACPlaying__FP13ATRACInstance(ATRACInstance *p);
extern void func_1E92E60(int result, long data);
extern void snd_SoundIsStillPlaying_CB(int sound, int callback, long argument);
extern void snd_StopSound(int sound);
extern void snd_PauseSound(int sound);
extern void snd_ContinueSound(int sound);
extern void snd_SetSoundVolPan(int sound, int volume, int pan);

void SND_UpdateATRAC__Fv(void) {
    ATRACInstance *p;
    ATRACInstance *q;
    unsigned int i;
    unsigned int *snd;
    float value;
    float vol;
    float low;
    float high;
    const float *v;
    const float *lo;
    const float *hi;
    const float *clamped;

    for (i = 0; i < 2; i++) {
        p = &g_AtracInstances[i];
        if (SND_IsATRACPlaying__FP13ATRACInstance(p)
            && *(snd = &g_AtracInstances[i].sound) != 0xFFFFFFFFu) {
            if (g_AtracInstances[i].callbackPending == 0) {
                p->callbackPending++;
                snd_SoundIsStillPlaying_CB(*snd,
                                           (int)func_1E92E60, (int)p);
            }
            if (p->stopRequest) {
                snd_StopSound(*snd);
                p->stopRequest = 0;
            } else {
                if (p->pauseRequest != p->pauseState) {
                    if (p->pauseRequest) {
                        snd_PauseSound(*snd);
                        p->pauseState = 1;
                    } else {
                        snd_ContinueSound(*snd);
                        p->pauseState = 0;
                    }
                }
                if (g_AtracInstances[i].fadeDuration != 0.0f) {
                    q = &g_AtracInstances[i];
                    value = (q->fadeEnd - q->fadeStart)
                            * (q->fadeTime / q->fadeDuration)
                            + q->fadeStart;
                    low = 0.0f;
                    high = 1.0f;
                    v = &value;
                    lo = &low;
                    hi = &high;
                    if (*v < *lo)
                        clamped = lo;
                    else if (*hi < *v)
                        clamped = hi;
                    else
                        clamped = v;
                    vol = *clamped;
                    q->volume = vol;
                    snd_SetSoundVolPan(q->sound, (int)(vol * 1024.0f), -2);
                    q->fadeTime = q->fadeTime + 0.033333335f;
                    if (q->fadeDuration <= q->fadeTime) {
                        q->fadeDuration = 0;
                        if (q->stopAfterFade) {
                            q->stopRequest = 1;
                            q->stopAfterFade = 0;
                        }
                    }
                }
            }
        }
    }
}
