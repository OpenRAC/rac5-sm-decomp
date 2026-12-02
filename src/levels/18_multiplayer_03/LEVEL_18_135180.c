/* LEVEL_18:0x135180 -- placement copy of LEVEL_16_1360D8.c: calls an optional helper with float fields, then resets a few object fields. */

extern char *D_001BEB84;
typedef struct GDE_Sound GDE_Sound;
typedef struct Voice Voice;

extern void func_072BC8(void *owner, GDE_Sound *sound, Voice **handle, int loop,
                        int sound_flags, int positional_flags, unsigned char priority, int active,
                        float volume_ratio, float pitch_ratio, float distance_ratio, float falloff_ratio);
extern void func_135940(char *a0);

void func_135180(char *s)
{
    char *p;
    unsigned char *q;
    char *r;
    char *t;

    if (s != 0) {
        p = D_001BEB84;
        if (p != 0) {
            func_072BC8(s, (GDE_Sound *)p, 0, 0, 0, 0, 0, 1,
                        *(float *)(p + 0x14), *(float *)(p + 0x18), *(float *)(p + 0x1C), *(float *)(p + 0x20));
        }
        r = *(char **)(s + 0x5C);
        t = *(char **)(s + 0x58);
        s[0x45] = 2;
        q = *(unsigned char **)(s + 0x54);
        func_135940(r);
        *(int *)t = 0;
        *(int *)(t + 0x28) = 2;
        if (q[0] != 0) {
            *(int *)(s + 0x70) = 0;
        }
    }
}
