typedef struct Voice Voice;

/* LEVEL_18:0x04A1A0 -- placement copy of LEVEL_01_050F30.c: when the object's mode halfword differs from the global mode word and the global mode is 3, sets a state word, starts a timed helper and, when a configuration record exists, a second helper with its floats; then adopts the global mode halfword. */
typedef struct { float f14; float f18; float f1C; float f20; } CfgFloats;
typedef struct { char pad00[0x14]; CfgFloats f; } Cfg;
typedef struct {
    char pad00[0x24];
    union {
        int w;
        unsigned short h;
    } mode;
    char pad28[0xC];
    Voice *voice;
} Global;
typedef struct { char pad00[0x108]; unsigned short mode; char pad10A[0x262]; int w36C; char pad370[0x22C]; int w59C; } Obj;

extern Global D_001EB978;
extern Cfg *D_001A35C4;
extern void func_06F370(int a, int b, int c, int d, float e, float f);
typedef struct GDE_Sound GDE_Sound;

extern void func_072BC8(void *owner, GDE_Sound *sound, Voice **handle, int loop,
                        int sound_flags, int positional_flags, unsigned char priority, int active,
                        float volume_ratio, float pitch_ratio, float distance_ratio, float falloff_ratio);

static __inline__ void Fire(int a, Voice **p)
{
    if (D_001A35C4 != 0) {
        func_072BC8((void *)a, (GDE_Sound *)D_001A35C4, p, 0, 0, 0, 0, 1,
                    D_001A35C4->f.f14, D_001A35C4->f.f18, D_001A35C4->f.f1C, D_001A35C4->f.f20);
    }
}

void func_04A1A0(Obj *o)
{
    Global *g = &D_001EB978;

    if (o->mode != g->mode.w) {
        if (g->mode.w == 3) {
            o->w36C = 0x21;
            func_06F370(o->w59C, 0x21, 0, 1, 0.3f, 0.0f);
            Fire(o->w59C, &g->voice);
        }
        o->mode = D_001EB978.mode.h;
    }
}
