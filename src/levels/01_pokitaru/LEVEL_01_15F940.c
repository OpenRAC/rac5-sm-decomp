/* LEVEL_01:0x15F940 -- starts the positional sound once, when the pending state is 0 and the second value of the third argument has dropped below -0.1333, then marks the state 2. */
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

    if (audio->state_120C == 0 && other[1] < -0.13333334f) {
        SND_PlayPositionalSound(audio->snd_1208, pos, 0.0f, 0, D_001F3FB8);
        audio->state_120C = 2;
    }
}
