/* USA LEVEL_01.REL [0x1650F8, 0x165320), alternate coefficient lifetimes.
 * The divpad route emits 564 of 552 bytes, with the first difference at +0x0.
 * This form keeps the four coefficients live across the initializer calls.
 */
typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Scale {
    int pad;
    float len;
} Scale;

typedef struct Basis {
    Vec4 a;
    Vec4 b;
    Vec4 c;
    char pad[0x58 - 0x30];
    Scale *scale;
} Basis;

typedef struct {
    unsigned char reserved_00[0x0C];
    const void *geometry[3];
    unsigned char reserved_18[0x1C];
} ShardCollisionEntry;

typedef struct {
    unsigned char reserved_00[4];
    const ShardCollisionEntry *entries;
    unsigned char reserved_08[0x37];
    unsigned char collision_mode;
} ShardModel;

typedef struct {
    void *previous;
    unsigned char reserved_04[0x0A];
    unsigned char type;
    unsigned char variant;
    void *object;
    void *next;
} GroundShardLink;

typedef struct {
    int reserved_00;
    float scale;
    float field_08;
    float field_0c;
    unsigned char reserved_10[0x68];
    GroundShardLink link;
} GroundShardState;

typedef struct {
    unsigned char reserved_00[0x40];
    const ShardModel *model;
    unsigned char collision_index;
    unsigned char reserved_45[0x13];
    GroundShardState *state;
    unsigned char reserved_5c[8];
    unsigned int flags;
    unsigned char reserved_68[8];
    float field_70;
} GroundShard;

typedef struct {
    unsigned char bytes[0x68];
} GroundShardVariant;

extern GroundShardVariant D_0022F6F8[];
extern int rand(void);
extern void func_1656C8(Basis *object);
extern int func_081D90(void *first, void *second, void *object);
extern void func_095570(GroundShardVariant *variant, GroundShardLink *link,
                        const Vec4 *first, const Vec4 *second, unsigned int flags);

int func_1650F8(GroundShard *object)
{
    GroundShardState *state = object->state;
    GroundShardLink *link = &state->link;
    const ShardCollisionEntry *collision;
    unsigned int flags;
    Vec4 first;
    Vec4 second;
    int variant;

    float random_scale = 4.6566128730773926e-10f;
    float second_scale = -0.16999998688697815f;
    float second_base = 0.41999998688697815f;
    float third_scale = 0.29999995231628418f;
    float third_base = 1.7999999523162842f;

    object->field_70 = ((float)rand() * random_scale)
                         * 5.0000972747802734f + 27.000539779663086f;
    state->field_08 = ((float)rand() * random_scale)
                        * second_scale + second_base;
    state->field_0c = ((float)rand() * random_scale)
                        * third_scale + third_base;
    state->scale = 0.1f;
    func_1656C8((Basis *)object);

    link->object = object;
    link->type = 2;
    link->next = 0;
    link->previous = 0;

    collision = &object->model->entries[object->collision_index];
    flags = (object->flags & 0x1420u) | 1u;
    if (collision->geometry[0])
        flags |= 0x80u;
    if (collision->geometry[1])
        flags |= 0x100u;
    if (collision->geometry[2])
        flags |= 0x200u;
    if (object->model->collision_mode == 1)
        flags |= 0x800u;
    if (object->flags & 8u)
        flags |= 0x400u;

    if (func_081D90(&first, &second, link->object)) {
        variant = second.x - first.x > 8.0f || second.z - first.z > 8.0f;
        link->variant = variant;
        func_095570(&D_0022F6F8[variant], link, &first, &second, flags);
    }
    return 1;
}
