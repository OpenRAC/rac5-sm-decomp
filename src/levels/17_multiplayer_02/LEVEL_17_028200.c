/* LEVEL_17:0x028200 -- placement copy of LEVEL_01_02AE38.c: starts the positional sound once, when the pending state is 0 and the second value of the third argument has dropped below -0.1333, then marks the state 1. */
typedef struct {
    char pad_00[0x150];
    void *snd_150;
    int state_154;
} Audio;

extern Audio D_001D1770;
extern unsigned int D_001950E4;
extern int SND_PlayPositionalSound(void *sound, const void *position, float unused, void *link, unsigned int flags)
    __asm__("SND_PlayPositionalSound__FP9GDE_SoundPC4VEC3fPP14SND_PositionalUi");

void func_028200(void *self, float *pos, float *other)
{
    Audio *audio = &D_001D1770;

    if (audio->state_154 == 0 && other[1] < -0.13333334f) {
        SND_PlayPositionalSound(audio->snd_150, pos, 0.0f, 0, D_001950E4);
        audio->state_154 = 1;
    }
}
