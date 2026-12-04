/* USA LEVEL_01.REL 0x02C6B0, 652-byte retail body.
 * pinned, gnu-ee-trial, -quiet -O2 -G0.
 * Linked 532 bytes with 158 differing words,
 * first difference +0x0 in LEVEL_01.
 * Find a measured signed remainder-by-15 control, then match the three rand
 * calls and the exact load order around cosf/sinf and the two 07A5C8 calls.
 */
typedef struct {
    char storage[0x5c];
} Effect;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char storage[0x18];
} EffectSpec;

extern Effect D_00231AF0[], D_002320B0[];
extern Vec3 D_00232730[], D_00232670[], D_0020D658;
extern EffectSpec D_0020D598[], D_0020D580;
extern int D_001F4554;
extern int rand(void);
extern float cosf(float);
extern float sinf(float);
extern void func_108D30(Effect *);
extern void func_07A5C8(Effect *, int, Vec3 *, Vec3 *, int, EffectSpec *, float);

void func_02C6B0(unsigned int index, int style, int reset)
{
    Effect *left = &D_00231AF0[index];
    Effect *right = &D_002320B0[index];
    Vec3 *origin = &D_00232670[index];
    Vec3 *offset = &D_00232730[index];
    float radians, unit, cosine, sine, duration;
    int frames;

    if (reset != 0) {
        func_108D30(left);
        func_108D30(right);
    }
    unit = (float)rand() * 4.656612873077393e-10f;
    radians = (unit + unit) * 3.141592741012573f;
    cosine = cosf(radians);
    sine = sinf(radians);

    offset->x = D_0020D658.x + cosine * 1.75f;
    offset->y = D_0020D658.y + sine * 1.75f;
    offset->z = D_0020D658.z + 0.0f;
    origin->x = D_0020D658.x + sine * 0.0f;
    origin->y = D_0020D658.y + -cosine * 0.0f;
    origin->z = D_0020D658.z + 0.0f;
    origin->z += 2.0f;

    frames = rand() % 15 + 15;
    duration = (float)rand() * 4.656612873077393e-10f * 0.199999988079071f + 0.050000004470348f;
    func_07A5C8(left, D_001F4554, origin, offset, frames, &D_0020D598[style], duration);
    func_07A5C8(right, D_001F4554, origin, offset, frames, &D_0020D580, duration);
}
