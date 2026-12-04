/*
 * USA LEVEL_03.REL 160490 with GCC -O2 -G0. The isolated representative link
 * is 984/976 bytes with 164 word differences, first at +0x50. Unify the
 * relocatable reference helper with its optional callback path. The first
 * mismatch is the destination of the mode guard, which must share the retail
 * failure path.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    unsigned char pad00[0x0C];
    void *region;
    void *shape;
    void *effect;
    unsigned char pad18[0x10];
    float scale;
    unsigned char pad2C[8];
} ModelVariant;

typedef struct {
    unsigned char pad00[4];
    ModelVariant *variants;
    unsigned char pad08[0x37];
    unsigned char kind;
} Model;

struct Src0133E8;
struct Seg0133E8;

typedef struct {
    unsigned char pad00[0xDC];
    void (*update)(struct Src0133E8 *);
} Hooks;

typedef struct {
    unsigned char pad00[0x29];
    unsigned char kind;
    unsigned char pad2A[2];
    struct Src0133E8 *reference;
    struct Src0133E8 *companion;
    void *part34;
    void *part38;
    void *part3C;
    void *part40;
} DroneParameters;

struct Src0133E8 {
    unsigned char pad00[0x30];
    Vec3 pos;
    unsigned char pad3C[4];
    Model *model;
    unsigned char variant;
    unsigned char mode;
    unsigned char pad46[2];
    Hooks *hooks;
    unsigned char pad4C[8];
    DroneParameters *parameters;
    struct Seg0133E8 *state;
    unsigned char pad5C[8];
    unsigned int flags;
    unsigned char pad68[0x0E];
    unsigned char countdown;
    unsigned char pad77;
    unsigned int state_flags;
};

struct Seg0133E8 {
    unsigned short id;
    unsigned char kind;
    unsigned char bank;
    struct Src0133E8 *source;
    Vec3 lo;
    Vec3 hi;
    unsigned char next_bank;
    unsigned char pad21;
    unsigned short flags;
    unsigned char pad24[0x1C];
    int attachment;
    unsigned char pad44[0x18];
    float tuning;
    unsigned char state_code;
    unsigned char pad61[4];
    unsigned char marker;
    unsigned char pad66;
    unsigned char countdown;
    unsigned char pad68[4];
};

typedef struct {
    unsigned char data[0x68];
} Bank;

extern Bank D_0024A578[];
extern unsigned char *D_0021F414;
extern int D_002336F0;
extern float D_00232D00[][4][4];

extern void *memset(void *dest, int value, unsigned int size);
extern void func_1619C8(struct Src0133E8 *object);
extern void func_162660(struct Src0133E8 *object);
extern int func_02F7B8(unsigned char *parameters, void *owner);
extern int func_168260(struct Src0133E8 *reference, struct Src0133E8 *owner,
                       DroneParameters *parameters, float low, float high);
extern void func_16AE70(struct Src0133E8 *companion, struct Src0133E8 *owner);
extern void func_013408(struct Seg0133E8 *state, struct Src0133E8 *object, int mode, int flags);
extern void func_094EA0(Bank *bank, struct Seg0133E8 *state, Vec3 *lo, Vec3 *hi, unsigned int flags);
extern int func_028170(void);

static __inline__ int fix_object(struct Src0133E8 **slot)
{
    struct Src0133E8 *object;

    if (*slot == 0)
        return 0;
    object = (struct Src0133E8 *)(D_0021F414 + (unsigned int)*slot);
    if (object->model == 0) {
        *slot = 0;
        return 0;
    }
    *slot = object;
    return 1;
}

static __inline__ int fix_part(void **slot)
{
    if (*slot == 0)
        return 0;
    *slot = D_0021F414 + (unsigned int)*slot;
    return 1;
}

static __inline__ void add_position(Vec3 *out, const Vec3 *offset, const Vec3 *origin)
{
    out->x = offset->x + origin->x;
    out->y = offset->y + origin->y;
    out->z = offset->z + origin->z;
}

int func_160490(struct Src0133E8 *object)
{
    struct Seg0133E8 *state = object->state;
    DroneParameters *parameters = object->parameters;
    void (*fallback)(struct Src0133E8 *);
    struct Src0133E8 *source;
    ModelVariant *variant;
    unsigned int flags, base, bank;
    int tuning_index;
    Vec3 lo, hi;

    memset(state, 0, sizeof(*state));
    object->state_flags = (object->state_flags & 0xFFF0FFFF) | 0x10000;
    if (object->mode >= 5)
        goto failed;

    object->hooks->update = func_1619C8;
    object->flags |= 0x1001000;
    func_02F7B8((unsigned char *)parameters, object);
    if (!fix_object(&parameters->reference))
        goto failed;

    if ((unsigned int)(object->mode - 3) >= 2)
        state->attachment = func_168260(parameters->reference, object, parameters, 0.5f, 1.0f);
    if (!fix_part(&parameters->part38))
        goto failed;
    fix_part(&parameters->part34);
    fix_part(&parameters->part3C);
    fix_part(&parameters->part40);

    if (object->mode == 4) {
        object->flags |= 0x400;
        fallback = func_162660;
        if (fix_object(&parameters->companion)) {
            if (parameters->companion->state->state_code < 12)
                func_16AE70(parameters->companion, object);
        } else if (fallback) {
            fallback(object);
        }
        parameters->kind = 3;
        object->flags |= 0x10;
    }

    object->model->variants[object->variant].scale = 1.0f;
    func_013408(state, object, 1, 0x1010);
    if (object->mode != 3) {
        source = state->source;
        add_position(&lo, &state->lo, &source->pos);
        add_position(&hi, &state->hi, &source->pos);
        flags = source->flags;
        base = flags & 0x1420;
        variant = &source->model->variants[source->variant];
        bank = state->next_bank;
        base |= variant->region ? 0x81 : 1;
        if (variant->shape)
            base |= 0x100;
        if (variant->effect)
            base |= 0x200;
        state->bank = bank;
        if (source->model->kind == 1)
            base |= 0x800;
        if ((flags >> 3) & 1)
            base |= 0x400;
        func_094EA0(&D_0024A578[bank], state, &lo, &hi, base | state->flags);
    }

    state->countdown = 0x1E;
    state->marker = 0x33;
    object->countdown = 0x1E;
    tuning_index = func_028170();
    state->tuning = D_00232D00[D_002336F0 - 1][tuning_index][0];
    return 1;

failed:
    return 0;
}
