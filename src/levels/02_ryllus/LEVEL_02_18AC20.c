/* LEVEL_02:0x18AC20 -- registers the object with the shared effect when one is set, spawns its marker, finishes it and counts the object when the progress block is armed. */
typedef struct Obj Obj;
typedef struct Voice Voice;
typedef struct GDE_Sound GDE_Sound;

struct GDE_Sound {
    char reserved[0x14];
    float volume_ratio, pitch_ratio, distance_ratio, falloff_ratio;
};

typedef struct {
    char pad0[9];
    unsigned char b09;
    char pad0A[3];
    unsigned char b0D;
} Progress;

extern GDE_Sound *D_0021CB10;
extern Progress D_00248430;

extern void func_0872A0(Obj *o, GDE_Sound *sound, Voice **handle, int loop,
                        int c4, int b1, unsigned char prio, int b0,
                        float f0, float f1, float f2, float f3);
extern void func_0F5AE0(unsigned int index, float *pos);
extern void func_18ACB8(Obj *o, int mode);

int func_18AC20(Obj *o)
{
    GDE_Sound *sound = D_0021CB10;
    Progress *p;

    if (sound != 0) {
        func_0872A0(o, sound, 0, 0, 0, 0, 0, 1,
                    sound->volume_ratio, sound->pitch_ratio,
                    sound->distance_ratio, sound->falloff_ratio);
    }
    func_0F5AE0(1, (float *)((char *)o + 0x30));
    func_18ACB8(o, 7);
    p = &D_00248430;
    if (p->b0D == 1) {
        p->b09 = p->b09 + 1;
    }
    return 3;
}
