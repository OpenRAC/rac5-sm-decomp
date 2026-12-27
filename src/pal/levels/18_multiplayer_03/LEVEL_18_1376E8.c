/* RAC5 role
 * Symbol: func_1376E8
 * Name: PlayFallSound
 * Kind: descriptive
 * Subsystem: Audio / Positional sounds
 * Confidence: high
 * Behavior: Plays the positional sound when the second component drops below -0.16 and
 *   the cooldown is zero. Resets the cooldown to two.
 * Evidence: func_137678 resolves sound key 0x03EB6DAE and func_1376B8 counts down the
 *   delay. The source of the tested vector is unclear.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x138980
 */
typedef struct {
    char pad_00[0x1208];
    void *snd_1208;
    int state_120C;
} Audio;

extern Audio D_002E3118;
extern unsigned int D_001A2F64;
extern int SND_PlayPositionalSound(void *sound, const void *position, float unused, void *link, unsigned int flags)
    __asm__("SND_PlayPositionalSound__FP9GDE_SoundPC4VEC3fPP14SND_PositionalUi");

void func_1376E8(void *self, float *pos, float *other)
{
    Audio *audio = &D_002E3118;

    if (audio->state_120C == 0 && other[1] < -0.16f) {
        SND_PlayPositionalSound(audio->snd_1208, pos, 0.0f, 0, D_001A2F64);
        audio->state_120C = 2;
    }
}
