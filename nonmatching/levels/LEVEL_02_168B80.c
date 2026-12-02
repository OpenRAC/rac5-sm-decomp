/*
 * USA LEVEL_02.REL 168B80 with GCC -O2 -G0. The isolated representative link
 * is 916/908 bytes with 200 word differences, first at +0x4. Recover the
 * three short-circuited fixup paths before the initializer body and compare
 * the +0x4 frame setup.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    unsigned char pad00[0x0C];
    void *p0C;
    void *p10;
    void *p14;
    unsigned char pad18[0x10];
    float scale;
    unsigned char pad2C[8];
} Variant;

typedef struct {
    unsigned char pad00[4];
    Variant *variants;
    unsigned char pad08[0x37];
    unsigned char kind;
} Model;

typedef struct Object Object;

typedef struct {
    unsigned char pad00[0xDC];
    void (*update)(Object *);
} Hooks;

typedef struct {
    unsigned char data[0x68];
} Bank;

typedef struct {
    unsigned int id;
    unsigned char pad04[0x0A];
    unsigned char kind;
    unsigned char bank;
    Object *owner;
    unsigned int w14;
} Node;

typedef struct {
    const void *table;
    Node node;
    unsigned char pad1C[0x44];
} State;

typedef struct {
    Vec3 position;
    unsigned int color;
    Object *first;
    Object *second;
    Object *third;
    unsigned int w1C;
    unsigned char attachment[0x3E];
    unsigned char event_bit;
    unsigned char event_threshold;
} Parameters;

struct Object {
    unsigned char pad00[0x30];
    Vec3 position;
    unsigned char pad3C[4];
    Model *model;
    unsigned char variant;
    unsigned char mode;
    unsigned char pad46[2];
    Hooks *hooks;
    unsigned char pad4C[8];
    void *parameters;
    State *state;
    unsigned char pad5C[8];
    unsigned int flags;
    unsigned char pad68[4];
    unsigned int w6C;
    unsigned char pad70[6];
    unsigned char b76;
    unsigned char b77;
    unsigned int state_flags;
};

typedef struct Mat_018F38 Matrix;

extern unsigned char *D_0021BD54;
extern const unsigned char D_00234AB0[];
extern unsigned char D_0024C650[];
extern Bank D_00246BF8[];
extern unsigned int D_0021C520;
extern unsigned int D_002AF2DC;

extern void *memset(void *dest, int value, unsigned int size);
extern void func_169690(Object *object);
extern void func_1698B8(Object *object, int old_mode, int new_mode);
extern void func_033C80(void *attachment, Object *object, State *target, unsigned char kind);
extern int func_088610(void *lo, void *hi, void *object);
extern void func_09BC40(Bank *bank, Node *node, Vec3 *lo, Vec3 *hi, unsigned int flags);
extern int func_027BF0(int category, int mask);
extern int func_0199C0(Matrix *first, Matrix *second, unsigned short *selector, unsigned char *info);
extern int func_03D480(char *object);
extern void func_169208(Object *object, int mode);

static __inline__ int fix_object(Object **slot)
{
    Object *object;

    if (*slot == 0)
        return 0;
    object = (Object *)(D_0021BD54 + (unsigned int)*slot);
    if (!object->model) {
        *slot = 0;
        return 0;
    }
    *slot = object;
    return 1;
}

int func_168B80(Object *object)
{
    Parameters *p = object->parameters;
    State *state;
    Variant *variant;
    Vec3 lo;
    Vec3 hi;
    unsigned char event[16];
    unsigned int base, flags;
    int bank;

    if (!fix_object(&p->first) || !fix_object(&p->second) || !fix_object(&p->third))
        return 0;

    object->mode = 0;
    p->w1C = 0;
    p->position.x = object->position.x;
    p->position.y = object->position.y;
    p->position.z = object->position.z;
    object->model->variants[object->variant].scale = 0.3f;
    object->hooks->update = func_169690;
    func_1698B8(object, 3, 0);
    object->b77 = 0x20;
    object->b76 = 0x20;
    func_033C80(p->attachment, object, p->second->state,
                ((unsigned char *)p->second->parameters)[0x28]);
    p->color = 0xCC00FFFF;
    memset(object->state, 0, sizeof(*state));
    state = object->state;
    state->table = D_00234AB0;
    object->flags |= 0x1000;
    state->node.kind = 2;
    state->node.owner = object;
    state->node.w14 = 0;
    state->node.id = 0;

    base = object->flags;
    variant = &object->model->variants[object->variant];
    flags = (base & 0x1420) | (variant->p0C ? 0x81 : 1);
    if (variant->p10)
        flags |= 0x100;
    if (variant->p14)
        flags |= 0x200;
    if (object->model->kind == 1)
        flags |= 0x800;
    if ((base >> 3) & 1)
        flags |= 0x400;
    if (func_088610(&lo, &hi, state->node.owner)) {
        bank = 8.0f < hi.x - lo.x || 8.0f < hi.z - lo.z;
        state->node.bank = bank;
        func_09BC40(&D_00246BF8[bank], &state->node, &lo, &hi, flags | 0x10);
    }
    object->w6C = 0x88888888;
    object->state_flags = (object->state_flags & 0xFFF0FFFF) | 0x20000;

    if (func_027BF0(0x18, (1U << (p->event_bit & 31)) & 0xFF) &&
        func_0199C0(0, 0, 0, event) && p->event_threshold <= event[0] &&
        (unsigned char)func_03D480((char *)D_0024C650)) {
        func_169208(object, 0);
        func_1698B8(object, object->mode, 0x19);
    }
    D_0021C520 = (D_0021C520 & 0xF800FFFF) | (D_002AF2DC << 16);
    return 1;
}
