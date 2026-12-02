/* Handle the active launch state and account for a successful spawn. */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    Vec4 x;
    Vec4 y;
    Vec4 z;
    Vec4 position;
} Matrix;

typedef struct {
    unsigned char reserved_00[0x10];
    Vec3 axis;
} AxisSource;

typedef struct {
    unsigned char reserved_00[0xF8];
    int player;
    unsigned char reserved_FC[4];
    short mode;
    unsigned char reserved_102[0x16E];
    float strength;
    unsigned char reserved_274[0x328];
    AxisSource *axis_source;
    unsigned char reserved_5A0[0x448];
    unsigned char alternate;
    unsigned char reserved_9E9[3];
    Vec3 origin;
    Vec3 velocity;
} Owner;

typedef struct {
    Owner *owner;
    Vec3 direction;
} Work;

typedef struct {
    unsigned char reserved_00[0x46];
    unsigned char state;
    unsigned char reserved_47[0x11];
    Work *work;
} Actor;

typedef struct {
    unsigned char reserved_00[0x40];
    int amount;
} Gadget;

extern float func_07CFB8(int actor, int matrix, int attachment);
extern Actor *func_136060(Owner *owner, Actor *source, Vec4 *origin, Vec4 *direction,
                         float strength, float scale);
extern int func_024628(int slot, int player);

void func_156918(Actor *actor)
{
    Matrix attachment;
    Vec4 origin;
    Vec3 step;
    Vec4 direction;
    Owner *owner;
    Actor *spawn;
    float strength;
    float correction;

    if (actor->state != 1)
        return;

    owner = actor->work->owner;
    func_07CFB8((int)actor, (int)&attachment, 4);
    origin.x = attachment.position.x;
    origin.y = attachment.position.y;
    origin.z = attachment.position.z;
    origin.w = attachment.position.w;
    if (owner->alternate) {
        origin.x = owner->origin.x;
        origin.y = owner->origin.y;
        origin.z = owner->origin.z;
        step.x = owner->velocity.x * 0.02f;
        step.y = owner->velocity.y * 0.02f;
        step.z = owner->velocity.z * 0.02f;
        origin.x += step.x;
        origin.y += step.y;
        origin.z += step.z;
    } else {
        origin.x += attachment.y.x * 0.4f;
        origin.y += attachment.y.y * 0.4f;
        origin.z += attachment.y.z * 0.4f;
        if (owner->mode == 1)
            origin.y += 0.1f;
    }

    direction.x = actor->work->direction.x;
    direction.y = actor->work->direction.y;
    direction.z = actor->work->direction.z;
    strength = owner->strength + 0.4000000357627869f;
    correction = 0.09f / strength;
    direction.x += owner->axis_source->axis.x * correction;
    direction.y += owner->axis_source->axis.y * correction;
    direction.z += owner->axis_source->axis.z * correction;
    direction.w = 0.0f;
    spawn = func_136060(owner, actor, &origin, &direction, strength, 1.0f);
    if (spawn != 0) {
        Gadget *gadget;

        spawn->work->owner = owner;
        gadget = (Gadget *)func_024628(4, owner->player);
        gadget->amount--;
    }
    actor->state = 2;
}

/*
 * The pinned GNU EE division-padding link at the USA representative produced
 * 528 of 536 bytes with 105 differing words, first at +0x20. Revisit the vector
 * temporary and pointer lifetimes. A shared link also requires independently
 * reviewed placement-local bindings for the attachment, spawn and table calls.
 */
