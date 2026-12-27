/* RAC5 role
 * Symbol: func_1591B0
 * Name: PlayFallSound
 * Kind: descriptive
 * Subsystem: Audio / Positional sounds
 * Confidence: high
 * Behavior: Plays the positional sound when the second component drops below -0.16 and
 *   the cooldown is zero. Resets the cooldown to two.
 * Evidence: func_159140 resolves sound key 0x03EB6DAE and func_159180 counts down the
 *   delay. The source of the tested vector is unclear.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x15A4E8
 */
typedef struct {
    char pad_00[0x1208];
    void *snd_1208;
    int state_120C;
} Audio;

extern Audio D_003AE9B0;
extern unsigned int D_0020C638;
extern int SND_PlayPositionalSound(void *sound, const void *position, float unused, void *link, unsigned int flags)
    __asm__("SND_PlayPositionalSound__FP9GDE_SoundPC4VEC3fPP14SND_PositionalUi");

void func_1591B0(void *self, float *pos, float *other)
{
    Audio *audio = &D_003AE9B0;

    if (audio->state_120C == 0 && other[1] < -0.16f) {
        SND_PlayPositionalSound(audio->snd_1208, pos, 0.0f, 0, D_0020C638);
        audio->state_120C = 2;
    }
}
