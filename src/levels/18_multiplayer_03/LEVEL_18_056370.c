typedef struct Voice Voice;

/* LEVEL_18:0x056370 -- placement copy of LEVEL_01_064E88.c: when the state flag is clear and a global handle is set, calls a helper with the object's link, the handle, the flag address and the handle's float quad. */
typedef struct {
    char pad[0x38];
    Voice *voice;
} State;

typedef struct {
    char pad_00[0x14];
    float f_14;
    float f_18;
    float f_1C;
    float f_20;
} Thing;

typedef struct {
    char pad[0x59C];
    void *link;
} Obj;

extern State D_001EBBA8;
extern Thing *D_001A38C0;

typedef struct GDE_Sound GDE_Sound;

extern void func_072BC8(void *owner, GDE_Sound *sound, Voice **handle, int loop,
                        int sound_flags, int positional_flags, unsigned char priority, int active,
                        float volume_ratio, float pitch_ratio, float distance_ratio, float falloff_ratio);

void func_056370(Obj *o)
{
    State *s = &D_001EBBA8;
    Thing *t;
    void *link;
    Voice **flag;

    if (s->voice == 0) {
        link = o->link;
        t = D_001A38C0;
        flag = &s->voice;
        if (t != 0) {
            func_072BC8(link, (GDE_Sound *)t, flag, 0, 0, 0, 0, 1,
                        t->f_14, t->f_18, t->f_1C, t->f_20);
        }
    }
}
