/* LEVEL_18:0x10CFA8 -- same shape as LEVEL_08:0x1429A0, other module. */
typedef struct {
    char pad[0x14];
    float f14;
    float f18;
    float f1C;
    float f20;
} Obj;

extern Obj *D_1B5EC0;

typedef struct GDE_Sound GDE_Sound;
typedef struct Voice Voice;

extern void func_072BC8(void *owner, GDE_Sound *sound, Voice **handle, int loop,
                        int sound_flags, int positional_flags, unsigned char priority, int active,
                        float volume_ratio, float pitch_ratio, float distance_ratio, float falloff_ratio);

void func_10CFA8(void *a0)
{
    Obj *p = D_1B5EC0;

    if (p != 0) {
        func_072BC8(a0, (GDE_Sound *)p, 0, 0, 0, 0, 0, 1,
                    p->f14, p->f18, p->f1C, p->f20);
    }
}
