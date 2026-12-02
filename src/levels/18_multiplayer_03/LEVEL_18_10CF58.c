/* LEVEL_18:10CF58 -- forwards the caller's handle and the global descriptor's
   four floats to the level's routine. */
typedef struct GDE_Sound {
    char pad00[0x14];
    float volume_ratio;
    float pitch_ratio;
    float distance_ratio;
    float falloff_ratio;
} GDE_Sound;

extern GDE_Sound *D_001B5EBC;
typedef struct Voice Voice;

extern void func_072BC8(void *owner, GDE_Sound *sound, Voice **handle, int loop,
                        int sound_flags, int positional_flags, unsigned char priority, int active,
                        float volume_ratio, float pitch_ratio, float distance_ratio, float falloff_ratio);

void func_10CF58(void *a0)
{
    GDE_Sound *g = D_001B5EBC;

    if (g != 0) {
        func_072BC8(a0, g, 0, 0, 0, 0, 0, 1,
                    g->volume_ratio, g->pitch_ratio, g->distance_ratio, g->falloff_ratio);
    }
}
