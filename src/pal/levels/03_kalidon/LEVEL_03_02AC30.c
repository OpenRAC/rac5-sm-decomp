/* RAC5 role
 * Symbol: func_02AC30
 * Name: PlayBreakableSound
 * Kind: inferred
 * Subsystem: Gameplay / Breakable groups
 * Confidence: medium
 * Behavior: Play the stored positional sound once when the second vector component falls
 *   below -0.16. Latch the playback flag to suppress repeats.
 * Evidence: SND_PlayPositionalSound takes the supplied position and a sound from
 *   D_0024C5F0, also used by BreakGroupPiece. The sound name is unknown.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x02AD28
 */
typedef struct {
    char pad_00[0x150];
    void *snd_150;
    int state_154;
} Audio;

extern Audio D_0024C5F0;
extern unsigned int D_0020C638;
extern int SND_PlayPositionalSound(void *sound, const void *position, float unused, void *link, unsigned int flags)
    __asm__("SND_PlayPositionalSound__FP9GDE_SoundPC4VEC3fPP14SND_PositionalUi");

void func_02AC30(void *self, float *pos, float *other)
{
    Audio *audio = &D_0024C5F0;

    if (audio->state_154 == 0 && other[1] < -0.16f) {
        SND_PlayPositionalSound(audio->snd_150, pos, 0.0f, 0, D_0020C638);
        audio->state_154 = 1;
    }
}
