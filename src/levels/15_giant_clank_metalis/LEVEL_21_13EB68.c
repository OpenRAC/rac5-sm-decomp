/* RAC5 role
 * Symbol: func_13EB68
 * Name: AdvancePhasesAndEmitKeys
 * Kind: descriptive
 * Subsystem: Animation / Keyframe emission
 * Confidence: medium
 * Behavior: Refreshes the object from its source rows, then for each of two
 *   rows adds a rate, blended between a low and a high value, to a phase
 *   accumulator. When the phase reaches a whole step it forwards the key of
 *   that row, the blend factor, the number of whole steps and the fractional
 *   position to func_13E7C0. The fraction is kept as the new phase.
 * Evidence: The same accumulator pattern exists in the neighbouring body at
 *   0x2303D8. func_13E7C0 blends pairs of values from the forwarded key by the
 *   factor stored in the record. The purpose of the emitted items is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_21.REL + 0x13EB68; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_21.REL:0x13EB68 */
typedef struct Key {
    float values[26];
    int owner;
    char pad_6C[8];
} Key;

typedef struct Rate {
    float lo;
    float hi;
    Key key;
} Rate;

typedef struct Src {
    char pad_00[0xB0];
    Rate r[2];
} Src;

typedef struct Dst {
    char pad_00[0x60];
    float ph[2];
} Dst;

struct Blend {
    int f0;
    int f4;
    float *key;
    float t;
};

extern float floorf(float x);
extern void func_0D0450(void *a, void *b, int c);
extern void func_13E7C0(int unused, struct Blend *p, void *q, float u, float v);

static __inline__ float Mix(const float *a, const float *b, float t)
{
    return (*b - *a) * t + *a;
}

void func_13EB68(Dst *dst, Src *src, float t)
{
    struct Blend blend;
    struct Blend *bp;
    unsigned i;
    float *php;

    func_0D0450(dst, (char *)src + 0x10, 2);
    blend.f0 = (int)((char *)dst + 0x30);
    bp = &blend;
    blend.f4 = (int)((char *)dst + 0x48);
    blend.t = t;
    php = dst->ph;
    for (i = 0; i < 2; php++, i++) {
        Key *key;
        float v;
        float inv;
        float p, q, n;
        int owner;

        key = &src->r[i].key;
        blend.key = key->values;
        v = Mix(&src->r[i].lo, &src->r[i].hi, t);
        owner = key->owner;

        if (v != 0.0f)
            inv = 1.0f / v;
        else
            inv = 0.0f;
        p = *php;
        q = p + v;
        n = floorf(q);
        if (n > 0.0f) {
            func_13E7C0(owner, bp, (void *)(int)n, (1.0f - p) * inv, inv);
            *php = q - n;
        } else {
            *php = q;
        }
    }
}
