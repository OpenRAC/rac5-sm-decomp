/* USA LEVEL_15.REL and LEVEL_21.REL at 0x138FA8.
 * Linked with gnu-ee-trial, 860 of 864 bytes.
 * 113 differing words by offset, first difference at +0x14C.
 * The branch displacement follows a missing divide-delay word at +0x198.
 * Reopen when a qualified divide-latency route can account for one interlock
 * word and pass the linked controls.
 */
typedef struct Sub08 {
    int w[2];
} Sub08;

typedef struct Sub1C {
    int w[7];
} Sub1C;

typedef struct Sub0C {
    Sub1C *p00;
    int w04;
    int w08;
} Sub0C;

typedef struct Sub110 {
    int w[0x44];
} Sub110;

typedef struct LaunchObject {
    char pad00[0x54];
    char *parameters;
} LaunchObject;

typedef struct Obj139308 {
    int x00;
    Sub08 *p04;
    unsigned char pad08[0x20];
    Sub0C *p28;
    Sub110 *p2C;
    unsigned char pad30[0x68];
    int rand98;
} Obj139308;

extern void func_138F48(float *dst, float *src, float scale);
extern void func_138F08(float *dst, float *src, float scale);
extern void func_138EE8(int *dst, int *src);
extern int func_022148(void);
extern void func_10ABD8(int, Sub110 *);

void func_138FA8(void *object, Obj139308 *state)
{
    Sub0C *group = state->p28;
    Sub110 *block = state->p2C;
    char *setup = (char *)block;
    char *source = ((LaunchObject *)object)->parameters;
    int *count = state->p04->w;
    char *record = (char *)group->p00;
    char *dst = (char *)state;
    char *source_angles = source + 0x28;
    float minimum;

    *(int *)setup = 0;
    func_138F48((float *)(dst + 0x14), (float *)(source + 0x1C), 1.0f);
    func_138F08((float *)(dst + 0x24), (float *)(source + 0xC), 30.0f);
    func_138F48((float *)(dst + 0x34), (float *)source_angles, -1.0f);
    func_138F48((float *)(dst + 0x54), (float *)source_angles, 1.0f);
    func_138F08((float *)(dst + 0x60), (float *)(source + 0x18), 30.0f);
    func_138F08((float *)(dst + 0x64), (float *)(source + 0x10), 30.0f);
    func_138F08((float *)(dst + 0x70), (float *)(source + 0x3C), 0.01745329238474369f);
    func_138F08((float *)(dst + 0x74), (float *)(source + 0x40), 0.01745329238474369f);
    func_138F08((float *)(dst + 0x78), (float *)(source + 0x44), 0.01745329238474369f);
    func_138F48((float *)(dst + 0x7C), (float *)(source + 0x48), 1.0f);
    func_138F08((float *)(dst + 0x90), (float *)(source + 0x14), 30.0f);
    func_138EE8(count, (int *)(source + 0x34));
    func_138EE8(count + 1, (int *)(source + 0x38));
    if ((unsigned char)func_022148()) {
        count[0] = count[0] * 3 / 2;
        count[1] = count[1] * 3 / 2;
        *(float *)(dst + 0x90) /= 1.5f;
    }

    func_138F08((float *)(record + 4), (float *)(source + 0x60), 0.01745329238474369f);
    func_138F08((float *)(record + 8), (float *)(source + 0x64), 0.01745329238474369f);
    func_138F08((float *)(record + 0xC), (float *)(source + 0x68), 0.01745329238474369f);
    func_138F48((float *)(record + 0x10), (float *)(source + 0x54), 1.0f);
    func_138F08((float *)(setup + 4), (float *)(source + 4), 1.0f);
    func_138F08((float *)(setup + 8), (float *)(source + 8), 1.0f);
    func_138F08((float *)(setup + 0xC), (float *)(source + 0x6C), 0.03333333507180214f);
    func_138F08((float *)(setup + 0x10), (float *)(source + 0x70), 0.0011111112544313073f);
    minimum = *(float *)(setup + 0xC) * 0.03333333507180214f;
    if (*(float *)(setup + 0x10) < minimum) {
        *(float *)(setup + 0x10) = minimum;
    }
    func_138F08((float *)(setup + 0x14), (float *)(source + 0x74), 0.03333333507180214f);
    func_138F08((float *)(setup + 0x18), (float *)(source + 0x78), 0.0011111112544313073f);
    func_138F08((float *)(setup + 0x1C), (float *)(source + 0x7C), 0.01745329238474369f);
    func_138F08((float *)(setup + 0x20), (float *)(source + 0x80), 0.01745329238474369f);
    func_138F08((float *)(setup + 0x34), (float *)(source + 0x84), 30.0f);
    func_138F08((float *)(setup + 0x38), (float *)(source + 0x88), 30.0f);
    func_138F48((float *)(setup + 0x3C), (float *)(source + 0x8C), 1.0f);
    func_138F08((float *)(setup + 0x48), (float *)(source + 0x98), 0.03333333507180214f);
    func_138F08((float *)(setup + 0x4C), (float *)(source + 0x9C), 0.0011111112544313073f);
    func_138F08((float *)(setup + 0x50), (float *)(source + 0xA0), 1.0f);
    func_138F08((float *)(setup + 0x54), (float *)(source + 0xA4), 1.0f);
    func_138F08((float *)(setup + 0x58), (float *)(source + 0xA8), 1.0f);
    func_10ABD8((int)group, block);
}
