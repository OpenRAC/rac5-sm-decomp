/* LEVEL_18.REL @ 0x125148 — 100 octets, lwc1 */
typedef struct {
    char pad14[0x14];
    float f14;
    float f18;
    float f1C;
    float f20;
} Q;

typedef struct {
    char pad58[0x58];
    int f58;
} Inner;

typedef struct {
    char pad58[0x58];
    Inner *f58;
} Outer;

extern Q *D_001BE970;

typedef struct GDE_Sound GDE_Sound;
typedef struct Voice Voice;

extern void func_072BC8(void *owner, GDE_Sound *sound, Voice **handle, int loop,
                        int sound_flags, int positional_flags, unsigned char priority, int active,
                        float volume_ratio, float pitch_ratio, float distance_ratio, float falloff_ratio);

void func_125148(Outer *a0)
{
    Q *q = D_001BE970;
    Inner *p = a0->f58;

    if (q != 0)
        func_072BC8(a0, (GDE_Sound *)q, 0, 0, 0, 0, 0, 1,
                    q->f14, q->f18, q->f1C, q->f20);
    p->f58 |= 1;
}
