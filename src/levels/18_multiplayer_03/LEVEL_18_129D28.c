/* LEVEL_18.REL:0x129D28 -- variant c: the raw frame pointer is loaded
   before the guard, its bias added inside. */
typedef struct {
    char pad_00[0x14];
    float f[4];
} Node;

extern Node *D_1BE9AC;
typedef struct GDE_Sound GDE_Sound;
typedef struct Voice Voice;

extern void func_072BC8(void *owner, GDE_Sound *sound, Voice **handle, int loop,
                        int sound_flags, int positional_flags, unsigned char priority, int active,
                        float volume_ratio, float pitch_ratio, float distance_ratio, float falloff_ratio);

typedef struct PlaybackState {
    char pad00[0x58];
    Voice *voice;
} PlaybackState;

void func_129D28(void *a0)
{
    Node *n = D_1BE9AC;
    PlaybackState *frame = *(PlaybackState **)((char *)a0 + 0x58);

    if (n) {
        func_072BC8(a0, (GDE_Sound *)n, &frame->voice, 0, 0, 0, 0, 1,
                    n->f[0], n->f[1], n->f[2], n->f[3]);
    }
}
