/* RAC5 role
 * Symbol: func_15F940
 * Name: PlayFallSound
 * Kind: descriptive
 * Subsystem: Audio / Positional sounds
 * Confidence: high
 * Behavior: Plays the positional sound when the second component drops below -0.16 and
 *   the cooldown is zero. Resets the cooldown to two.
 * Evidence: func_15F8D0 resolves sound key 0x03EB6DAE and func_15F910 counts down the
 *   delay. The source of the tested vector is unclear.
 * Scope: SCES_550.19, LEVEL_01.REL + 0x160C70
 */
typedef struct {
    char pad_00[0x1208];
    void *snd_1208;
    int state_120C;
} Audio;

extern Audio D_00393C08;
extern unsigned int D_001F3FB8;
extern int SND_PlayPositionalSound(void *sound, const void *position, float unused, void *link, unsigned int flags)
    __asm__("SND_PlayPositionalSound__FP9GDE_SoundPC4VEC3fPP14SND_PositionalUi");

void func_15F940(void *self, float *pos, float *other)
{
    Audio *audio = &D_00393C08;

    if (audio->state_120C == 0 && other[1] < -0.16f) {
        SND_PlayPositionalSound(audio->snd_1208, pos, 0.0f, 0, D_001F3FB8);
        audio->state_120C = 2;
    }
}
