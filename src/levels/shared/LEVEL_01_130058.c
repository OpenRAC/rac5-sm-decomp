/* Stop the actor sound immediately and clear its handle. */
typedef struct SND_Positional SND_Positional;

typedef struct {
    char reserved[0xC0];
    SND_Positional *sound;
} SoundOwner;

extern void SND_StopPositionalSound__FP14SND_Positionalb(SND_Positional *sound, int immediate);

void func_130058(void *sub)
{
    SoundOwner *owner = sub;

    SND_StopPositionalSound__FP14SND_Positionalb(owner->sound, 1);
    owner->sound = 0;
}
