/* USA LEVEL_01.REL:1BC3F8. Retained C reconstruction.
 * pinned, gnu-ee-trial, -quiet -O2 -G0.
 * 604 of 652 bytes, 134 differing words. First byte at +0x8.
 * Reopen when the +0xDC reset consumer and the descriptor's init dispatcher
 * establish registration semantics, then the constant callback's direct and
 * indirect forms can be measured.
 */

typedef struct Object Object;
typedef struct Volume Volume;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 xyz;
    float w;
} Vec4;

typedef struct {
    Vec4 columns[4];
} Matrix;

typedef struct {
    unsigned char reserved00[0x28];
    float scale;
    unsigned char reserved2C[8];
} Variant;

typedef struct {
    unsigned char reserved00[4];
    Variant *variants;
} Class;

typedef struct {
    unsigned char reserved00[0x60];
    unsigned char member_count;
} Group;

typedef struct {
    unsigned char reserved00[0xDC];
    void (*reset)(Object *);
} ObjectCallbacks;

typedef struct {
    unsigned char record[0x5C];
    unsigned int field5C;
    unsigned char reserved60[0xC];
    float lifetime;
    unsigned int field70;
    unsigned char reserved74[8];
} State;

typedef struct {
    Object *attachment;
    unsigned char navigation[0x2C];
    Object *controller;
    unsigned char reserved34[4];
    unsigned int trigger;
    unsigned char reserved3C[0x10];
    union {
        unsigned int offset;
        Object *object;
    } group;
    unsigned int phase_four;
    Volume *volume;
    unsigned char reserved58[3];
    unsigned char only_phase_one;
} Properties;

struct Object {
    unsigned char reserved00[0x30];
    Vec3 position;
    unsigned char reserved3C[4];
    Class *class_data;
    unsigned char variant, phase;
    unsigned char reserved46[2];
    ObjectCallbacks *callbacks;
    unsigned char reserved4C[8];
    Properties *properties;
    union {
        State *state;
        Group *group;
    } local;
    unsigned char reserved5C[8];
    unsigned int flags;
    unsigned char reserved68[0x10];
    unsigned int flags78;
};

typedef struct {
    unsigned char reserved00[8];
    float lifetime;
    unsigned char reserved0C[4];
} Lifetime;

extern unsigned char *D_00206D94;
extern Lifetime D_00219E00[][4];
extern int D_0021A7F0;
extern void *memset(void *, int, unsigned int);
extern int func_018F38(Matrix *, Matrix *, unsigned short *, unsigned char *);
extern int func_084708(Volume *, Vec3 *);
extern int func_02F930(unsigned char *, Object *);
extern int func_014058(Vec3 *, float *, int, float);
extern void func_0133E8(unsigned char *, Object *, int, int);
extern void func_16F930(Object *, Object *, void (*)(Object *));
extern void func_1661E0(Object *, Object *, void (*)(Object *, Vec3 *));
extern int func_028290(void);
extern void func_1BE468(Object *);
extern void func_1BEE10(Object *);
extern void func_1BEF80(Object *, Vec3 *);

int func_1BC3F8(Object *object)
{
    State *state = object->local.state;
    Properties *props = object->properties;
    Matrix matrix;
    Object *group;
    int index;

    memset(state, 0, sizeof(*state));
    object->flags78 = (object->flags78 & 0xFFF0FFFF) | 0x20000;
    object->callbacks->reset = func_1BE468;
    state->field5C = 0;
    state->field70 = 0;

    if (props->volume != 0 && func_018F38(&matrix, 0, 0, 0) &&
        func_084708(props->volume, &matrix.columns[3].xyz))
        return 0;
    if (object->phase >= 5 || props->trigger == 0)
        return 0;
    if (!func_02F930(props->navigation, object) || props->attachment == 0)
        return 0;
    if (props->only_phase_one != 0) {
        if (object->phase != 1)
            return 0;
        object->flags |= 0x20;
    }

    func_014058(&object->position, 0, 1, 0.5f);
    object->flags |= 0x1000;
    func_0133E8(state->record, object, 1, 0x1010);
    if (props->controller != 0) {
        if (props->group.offset != 0)
            return 0;
        func_1661E0(props->controller, object, func_1BEF80);
    } else {
        group = 0;
        if (props->group.offset != 0) {
            group = (Object *)(D_00206D94 + props->group.offset);
            if (group->class_data == 0)
                group = 0;
            props->group.object = group;
        }
        if (group != 0) {
            if (group->local.group->member_count < 12)
                func_16F930(group, object, func_1BEE10);
        } else {
            func_1BEE10(object);
        }
    }

    if (object->phase == 4 && props->phase_four == 0)
        return 0;
    object->class_data->variants[object->variant].scale = 1.1f;
    object->flags |= 0x1000000;
    index = func_028290();
    state->lifetime = D_00219E00[D_0021A7F0 - 1][index].lifetime;
    return 1;
}
