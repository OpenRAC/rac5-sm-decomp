/* USA LEVEL_02.REL:1C1F78. A segment sweep first queries the collision lists, then optionally notifies the encountered actors.
 * Measured with pinned and gnu-ee-trial.
 * LEVEL_02.REL:1C1F78: 1036/1040 linked bytes,
 * 229 differing words, first difference +0x0.
 * Reopen when the following can be tested. Trace two concrete class
 * callbacks through the descriptor's contact slot and confirm the contact
 * table's row selection before refining stack allocation.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct Node Node;
typedef struct Object Object;

typedef struct {
    char pad00[0x14];
    Object *linked;
    char pad18[4];
    unsigned char active;
} Source;

struct Node {
    char pad00[0x0c];
    unsigned short flags;
};

typedef struct {
    char pad00[0x20];
    void (*contact)(Object *target, int a, int b, Vec4 *start, Vec3 *delta,
                    Object *source, float strength);
} Class;

struct Object {
    char pad00[0x10];
    Vec3 velocity;
    char pad1c[0x24];
    Class *type;
    char pad44[0x10];
    Source *source;
    Node *node;
};

typedef struct {
    float reach;
    Source *source;
} Query;

typedef struct {
    Vec3 point;
    unsigned short id, slot;
    Object *target;
    unsigned int kind;
} Contact;

typedef struct {
    char pad00[0x59c];
    Object *actor;
} Scene;

typedef struct {
    int field00;
    float strength;
    char pad08[8];
} ContactSettings;

extern float sqrtf(float);
extern int func_021710(Query *, Contact *, Vec4 *, Vec3 *, unsigned int,
                       unsigned int, unsigned int, float);
extern unsigned int func_01D328(Object **, unsigned int, Vec4 *, Vec3 *,
                                 unsigned int, unsigned int, unsigned int,
                                 unsigned int, float);
extern void func_1BEC38(Object *, int, int);
extern int func_028A78(void);
extern int func_03EBA0(void);
extern int func_0255F8(void *, void *, void *);
extern void func_1C1E38(Object *, int, int);
extern Vec3 D_0022CE08;
extern Scene *D_002095A4;
extern int D_0022F770;
extern ContactSettings D_0022EDA0[][4];

static __inline__ void Subtract(Vec3 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float MagnitudeSquared(const Vec3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

static __inline__ void Scale(Vec3 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

int func_1C1F78(Object *object, Vec4 *start, Vec4 *end)
{
    Contact contact;
    Vec3 direction, delta, velocity;
    Query query;
    Node *node = object->node;
    float length;

    Subtract(&direction, end, start);
    query.source = object->source;
    length = MagnitudeSquared(&direction);
    if (length < 2.384185791015625e-7f) {
        length = 0.0f;
    } else {
        length = sqrtf(length);
        Scale(&direction, 1.0f / length);
    }
    if (!func_021710(&query, &contact, start, &direction, 0x29, 0, 0, length)) {
        Object *targets[32];
        unsigned int count, i;
        int contacted = 0;

        if (query.source->linked)
            func_1BEC38(query.source->linked, -1, 8);
        node->flags |= 8;
        Subtract(&delta, end, start);
        length = MagnitudeSquared(&delta);
        if (length < 2.384185791015625e-7f) {
            direction.x = D_0022CE08.x;
            direction.y = D_0022CE08.y;
            direction.z = D_0022CE08.z;
            length = 0.0f;
        } else {
            length = sqrtf(length);
            direction = delta;
            Scale(&direction, 1.0f / length);
        }
        count = func_01D328(targets, 32, start, &direction, 0x129, 0x101, 0xffff, 1, length);
        node->flags &= ~8;
        if (query.source->linked)
            func_1BEC38(query.source->linked, -9, 0);

        for (i = 0; i < count; ++i) {
            Object *target = targets[i];
            Class *type = target->type;
            if (type == object->type)
                continue;
            contacted = 1;
            if (type && type->contact) {
                int slot;
                Subtract(&delta, end, start);
                type = target->type;
                slot = func_028A78();
                type->contact(target, 1, 1, start, &delta, object,
                              D_0022EDA0[D_0022F770 - 1][slot].strength);
                if (target == D_002095A4->actor && func_03EBA0() &&
                    func_0255F8((void *)7, (void *)0x10, (void *)-1))
                    query.source->active = 0;
            }
        }
        if (!contacted)
            return 0;
    }
    velocity.x = -object->velocity.x;
    velocity.y = -object->velocity.y;
    velocity.z = -object->velocity.z;
    func_1C1E38(object, (int)end, (int)&velocity);
    return 1;
}
