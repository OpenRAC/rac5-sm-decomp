/* Initialize the ShockSoldier collision record and enter its active state.
 *
 * The pinned USA link emits 416 bytes for the 432-byte body. The first
 * difference is +0x04. Reopen by tracing the derived model-vector pointers
 * and their lifetimes across the collision-record calls.
 */
typedef struct {
    float x, y, z;
} Point;

typedef struct {
    unsigned char reserved_00[0x0c];
    const void *shape;
    const void *center;
    const void *extent;
    unsigned char reserved_18[0x1c];
} ModelPart;

typedef struct {
    unsigned char reserved_00[4];
    const ModelPart *parts;
    unsigned char reserved_08[0x37];
    unsigned char keep_orientation;
} ActorClass;

typedef struct {
    unsigned char reserved_00[0x30];
    Point position;
    unsigned char reserved_3c[4];
    const ActorClass *class_info;
    unsigned char part;
    unsigned char reserved_45[0x1f];
    unsigned int flags;
} Target;

typedef struct {
    unsigned char reserved_00[3];
    unsigned char previous_zone;
    const Target *target;
    Point begin_offset;
    Point end_offset;
    unsigned char zone;
    unsigned char reserved_21;
    unsigned short flags;
    unsigned char reserved_24[8];
    float distance;
    unsigned char reserved_30[0x28];
    void *contacts[4];
    unsigned char reserved_68[0x30];
    float interval;
    Point scale;
    unsigned char reserved_a8[7];
    unsigned char pending;
    unsigned char reserved_b0;
    unsigned char active;
} CollisionState;

typedef struct {
    unsigned char reserved_00[0x45];
    unsigned char state;
    unsigned char reserved_46[0x12];
    CollisionState *collision;
} Actor;

typedef struct {
    unsigned char reserved_00[4];
    float distance;
    unsigned char reserved_08[0x18];
} RangePreset;

typedef struct {
    unsigned char data[0x68];
} Zone;

extern int D_001D1A20;
extern const RangePreset D_001D0250[];
extern Zone D_001DE778[];
extern void func_1895B0(void *actor, void *scale);
extern void func_0857A0(const void *zone, CollisionState *state,
                        const Point *begin, const Point *end, unsigned int flags);
extern void func_17A3F0(Actor *actor, unsigned char state);

void func_17AC40(Actor *actor)
{
    CollisionState *state = actor->collision;
    const Target *target;
    const ActorClass *class_info;
    const ModelPart *part;
    Point begin;
    Point end;
    unsigned int flags;
    unsigned int zone;
    unsigned int i;

    state->interval = 3.0f;
    state->pending = 0;
    state->active = 0;
    state->distance = D_001D0250[D_001D1A20 - 16].distance;
    func_1895B0(actor, &state->scale);

    target = state->target;
    begin.x = state->begin_offset.x + target->position.x;
    begin.y = state->begin_offset.y + target->position.y;
    begin.z = state->begin_offset.z + target->position.z;
    end.x = state->end_offset.x + target->position.x;
    end.y = state->end_offset.y + target->position.y;
    end.z = state->end_offset.z + target->position.z;

    class_info = target->class_info;
    part = &class_info->parts[target->part];
    flags = (target->flags & 0x1420) | 1;
    if (part->shape != 0)
        flags |= 0x80;
    if (part->center != 0)
        flags |= 0x100;
    if (part->extent != 0)
        flags |= 0x200;
    if (class_info->keep_orientation == 1)
        flags |= 0x800;
    if (target->flags & 8)
        flags |= 0x400;
    zone = state->zone;
    state->previous_zone = zone;
    func_0857A0(D_001DE778[zone].data, state, &begin, &end, flags | state->flags);

    actor->state = 0xff;
    for (i = 0; i < 4; ++i)
        state->contacts[i] = 0;
    func_17A3F0(actor, 7);
}
