/* RAC5 role
 * Symbol: func_025388
 * Name: PlayBreakableSound
 * Kind: inferred
 * Subsystem: Gameplay / Breakable groups
 * Confidence: medium
 * Behavior: Play the stored positional sound once when the second vector component falls
 *   below -0.16. Latch the playback flag to suppress repeats.
 * Evidence: SND_PlayPositionalSound takes the supplied position and a sound from
 *   D_00137DF0, also used by BreakGroupPiece. The sound name is unknown.
 * Scope: SCES_550.19, LEVEL_20.REL + 0x0253F0
 */
typedef struct {
    char pad_00[0x150];
    void *snd_150;
    int state_154;
} Audio;

extern Audio D_00137DF0;
extern unsigned int D_001041C4;
extern int SND_PlayPositionalSound(void *sound, const void *position, float unused, void *link, unsigned int flags)
    __asm__("SND_PlayPositionalSound__FP9GDE_SoundPC4VEC3fPP14SND_PositionalUi");

void func_025388(void *self, float *pos, float *other)
{
    Audio *audio = &D_00137DF0;

    if (audio->state_154 == 0 && other[1] < -0.16f) {
        SND_PlayPositionalSound(audio->snd_150, pos, 0.0f, 0, D_001041C4);
        audio->state_154 = 1;
    }
}
