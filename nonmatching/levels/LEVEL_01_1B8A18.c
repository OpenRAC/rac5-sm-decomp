/* USA LEVEL_01.REL [0x1B8A18, 0x1B8BBC), TitaniumBolt initializer.
 * Pinned GNU EE -O2 -G0 links 420 bytes with 12 differing words in
 * Pokitaru from +0xD8. Reopen when the original argument-table lifetimes
 * before the animation loop can be recovered. */
typedef struct {
    float words[16];
} Transform;

typedef struct {
    float angle;
    float extent;
    float other_angle;
    float height;
    float upper;
    float lower;
    unsigned int field_18;
} AnimatedPart;

typedef struct {
    Transform transform;
    AnimatedPart animation[2];
    unsigned char pad_78[0xC];
    unsigned int field_84, field_88, field_8C;
    unsigned int bolt_id;
    unsigned int field_94;
    unsigned char field_98;
} BoltState;

typedef struct {
    unsigned char pad_00[0x18];
    unsigned int bolt_id;
    unsigned char bolt_index;
} BoltConfig;

typedef struct {
    Transform transform;
    unsigned char pad_40[0x14];
    BoltConfig *config;
    BoltState *state;
    unsigned char pad_5C[8];
    unsigned int flags;
    unsigned char pad_68[0xE];
    unsigned char field_76, field_77;
} Bolt;

extern unsigned int D_0021A7F0;
extern const float D_002286C8[], D_002286D8[], D_002286E0[], D_002286E8[];
extern unsigned int func_0284A8(unsigned int, unsigned int);
extern int func_014058(float *, float *, int, float);
extern void func_0EA9D8(AnimatedPart *, float, float, float, float);

int func_1B8A18(Bolt *bolt)
{
    BoltConfig *config = bolt->config;
    BoltState *state = bolt->state;
    unsigned int id = config->bolt_id;
    AnimatedPart *part;
    const float *extent, *spread, *angle, *height;
    int i;

    if (id == 0)
        id = D_0021A7F0;
    state->bolt_id = id;
    if (func_0284A8(id, config->bolt_index))
        return -1;

    state->transform = bolt->transform;
    part = state->animation;
    func_014058(&state->transform.words[12], 0, 1, 1.0f);
    bolt->field_76 = 60;
    bolt->flags |= 0x4000;
    bolt->field_77 = 60;

    height = D_002286E8;
    angle = D_002286E0;
    spread = D_002286D8;
    extent = D_002286C8;
    i = 1;
    do {
        func_0EA9D8(part++, *extent++, *spread++, *angle++, *height++);
    } while (--i >= 0);

    state->field_98 = 0;
    state->field_84 = 0;
    state->field_88 = 0;
    state->field_8C = 0;
    state->field_94 = 0;
    return 1;
}
