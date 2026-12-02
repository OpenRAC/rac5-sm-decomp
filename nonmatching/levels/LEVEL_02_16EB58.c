/*
 * USA LEVEL_02.REL 16EB58 with GCC -O2 -G0. The isolated representative link
 * is 1224/1212 bytes with 303 word differences, first at +0x0. Recover the
 * original model search and vector copy shape, then verify the stack slots
 * and rand offsets on a second isolated link.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    unsigned char pad00[0x24];
    unsigned int hash;
    unsigned char pad28[0x1C];
} Item;

typedef struct {
    unsigned char pad00[0x34];
    Item *items;
    unsigned int count;
} Table;

typedef struct {
    unsigned char pad00[0x14];
    float f14, f18, f1C, f20;
} SoundPreset;

typedef struct Object Object;

typedef struct {
    Object *reserved;
    Object *previous;
    Object *replacement;
    Object *parent;
} Slots;

struct Object {
    Vec4 orientation[3];
    Vec4 position;
    unsigned char pad40[0x14];
    Slots *slots;
    unsigned char pad58[0x0C];
    unsigned int flags;
};

extern Table *D_0021BD50;
extern SoundPreset *D_0021C534;
extern unsigned int D_00234E90;
extern int D_00234EA0;
extern float D_00234E60;
extern Vec4 D_0022CD40[4];

extern int rand(void);
extern Object *func_082E40(Item *item, int variant, Object *owner, int alpha);
extern void func_082F58(Object *object, int notify);
extern void func_169208(Object *object, int mode);
extern void func_0872A0(Object *object, int sound, void *handle, int loop, int c4,
                       int b1, unsigned char priority, int b0,
                       float f0, float f1, float f2, float f3);
extern void func_12C460(Vec4 *out, Object *transform, Vec4 *in);
extern void func_0EB5D8(int first, void *point, void *velocity, unsigned int color,
                       float f0, float f1, float f2, float f3,
                       float f4, float f5, float f6, int fifth, int sixth, float f7,
                       int seventh, int eighth, int ninth, void *original);

static __inline__ void copy_vector(Vec4 *out, const Vec4 *value)
{
    out->x = value->x;
    out->y = value->y;
    out->z = value->z;
    out->w = value->w;
}

static __inline__ float unit_random(void)
{
    return (float)rand() * (1.0f / 2147483648.0f);
}

void func_16EB58(Object *object)
{
    Slots *slots = object->slots;
    SoundPreset *sound = D_0021C534;
    Item *items, *item;
    Object *replacement;
    unsigned int i, count;
    float spread;
    float f0, f4, f5, f7;
    Vec4 point;
    Vec3 velocity;
    int kind;

    if (sound) {
        func_0872A0(object, (int)sound, 0, 0, 0, 0, 0, 1,
                    sound->f14, sound->f18, sound->f1C, sound->f20);
    }

    count = D_0021BD50->count;
    item = 0;
    if (count != 0) {
        items = D_0021BD50->items;
        for (i = 0; i < count; ++i) {
            if (items[i].hash == D_00234E90) {
                item = &items[i];
                break;
            }
        }
    }
    replacement = item ? func_082E40(item, D_00234EA0, slots->previous, 0xFF) : 0;
    slots->replacement = replacement;
    copy_vector(&replacement->orientation[2], &D_0022CD40[2]);
    copy_vector(&replacement->orientation[0], &D_0022CD40[0]);
    copy_vector(&replacement->orientation[1], &D_0022CD40[1]);
    copy_vector(&replacement->position, &D_0022CD40[3]);
    copy_vector(&slots->replacement->position, &object->position);
    func_082F58(slots->previous, 1);
    slots->previous = 0;

    spread = D_00234E60;
    for (i = 0; i < 12; ++i) {
        point.x = 0.0f;
        point.y = unit_random() * 0.6f + 0.0f;
        point.w = 1.0f;
        point.z = unit_random() * -0.3f + 0.15f;
        func_12C460(&point, object, &point);
        velocity.x = unit_random() * -0.15f + 0.075f;
        velocity.y = unit_random() * -0.075f + 0.15f;
        velocity.z = unit_random() * -0.15f + 0.075f;
        f7 = unit_random() * spread + 0.0f;
        f4 = unit_random() * -0.40000004f + 0.20000002f;
        f5 = unit_random() * spread + 0.0f;
        f0 = unit_random() * -0.4f + 0.2f;
        kind = i & 1 ? 0x11 : 0x12;
        func_0EB5D8(0, &point, &velocity, 0x50B09060,
                    f0, 0.005f, 30.0f, 15.0f, f4, f5, 1.0f, 1, kind, f7,
                    0, 0, 0, (void *)-1);
    }

    if (slots->parent && (slots->parent->flags & 1))
        func_169208(slots->parent, 0);
    func_082F58(object, 1);
}
