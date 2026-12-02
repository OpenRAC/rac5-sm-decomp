/* LEVEL_18:0x1766A8 -- placement copy of LEVEL_01_1AB860.c: starts a timed state on the object, notifies a helper pair and adjusts a status byte. */

extern int D_001D1A20;
extern unsigned char D_001DFFB0[];
extern char *D_001BF854;

extern int func_021710(int a0, int a1);
extern void func_06F370(void *o, int a1, int a2, int a3, float f12, float f13);
typedef struct GDE_Sound GDE_Sound;
typedef struct Voice Voice;

extern void func_072BC8(void *owner, GDE_Sound *sound, Voice **handle, int loop,
                        int sound_flags, int positional_flags, unsigned char priority, int active,
                        float volume_ratio, float pitch_ratio, float distance_ratio, float falloff_ratio);

void func_1766A8(char *a0)
{
    char *s0;
    int s1;
    char *g;

    s0 = *(char **)(a0 + 0x58);
    s1 = func_021710(8, *(int *)(*(char **)s0 + 0xF8));
    *(float *)(s0 + 0x10) = 60.0f;
    *(int *)(s0 + 0x14) = 3;
    func_06F370(a0, 3, 0, 1, 0.1f, 0.0f);
    a0[0x45] = 8;
    *(int *)(s1 + 0x40) = *(int *)(s1 + 0x40) - 1;
    g = D_001BF854;
    if (g != 0) {
        func_072BC8(a0, (GDE_Sound *)g, 0, 0, 0, 0, 0, 1,
                    ((float *)g)[5], ((float *)g)[6], ((float *)g)[7], ((float *)g)[8]);
    }
    if (D_001D1A20 == 7 && (D_001DFFB0[0xD] >= 1 && D_001DFFB0[0xD] <= 0x3F)) {
        D_001DFFB0[0xD] = 0x80;
    } else if (D_001D1A20 == 9 && (D_001DFFB0[0xD] >= 1 && D_001DFFB0[0xD] <= 0x3F)) {
        D_001DFFB0[0xD] = 0x80;
    }
}
