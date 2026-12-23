/* RAC5 role
 * Symbol: func_162618
 * Name: FireShot
 * Kind: descriptive
 * Subsystem: Gadgets / Fire
 * Confidence: high
 * Behavior: Does nothing unless the fire state is 1. It takes the muzzle
 *   joint of the gadget, moved forward by 0.4 units, or the stored muzzle
 *   point plus a fiftieth of the velocity when the owner is riding. The stored
 *   aim direction is lifted by the axis of the target in proportion to the
 *   range, a shot is created with both, one round is taken from the ammunition
 *   and the fire state becomes 2.
 * Evidence: func_080418 writes the matrix of a joint, func_142470 creates
 *   the shot of the owner and func_0242A8 returns the gadget record of the
 *   player. The names riding and lift describe the use seen here and are not
 *   proven.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x162618; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x162618 */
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
    Vec4 right;
    Vec4 up;
    Vec4 front;
    Vec4 position;
} Matrix;

typedef struct {
    char pad_00[0x10];
    Vec3 axis;
} Target;

typedef struct {
    char pad_00[0xF8];
    int player;
    char pad_FC[4];
    short mode;
    char pad_102[0x16E];
    float range;
    char pad_274[0x328];
    Target *target;
    char pad_5A0[0x448];
    unsigned char riding;
    char pad_9E9[3];
    Vec3 muzzle;
    Vec3 velocity;
} Owner;

typedef struct {
    Owner *owner;
    Vec3 direction;
} State;

typedef struct {
    char pad_00[0x46];
    unsigned char fire_state;
    char pad_47[0x11];
    State *record;
} Object;

typedef struct {
    char pad_00[0x40];
    int ammo;
} Gadget;

extern float func_080418(Object *object, Matrix *matrix, int joint);
extern Object *func_142470(Owner *owner, Object *source, Vec4 *position, Vec4 *direction, float range, float scale);
extern Gadget *func_0242A8(int kind, int player);

static __inline__ void Copy4(Vec4 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ void Copy3(Vec4 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Scale(Vec4 *out, const Vec3 *in, float factor)
{
    out->x = in->x * factor;
    out->y = in->y * factor;
    out->z = in->z * factor;
}

static __inline__ void Add(Vec4 *out, const Vec4 *in)
{
    out->x += in->x;
    out->y += in->y;
    out->z += in->z;
}

static __inline__ void AddScaled(Vec4 *out, const Vec4 *in, float factor)
{
    out->x += in->x * factor;
    out->y += in->y * factor;
    out->z += in->z * factor;
}

static __inline__ void AddScaled3(Vec4 *out, const Vec3 *in, float factor)
{
    out->x += in->x * factor;
    out->y += in->y * factor;
    out->z += in->z * factor;
}

void func_162618(Object *object)
{
    Matrix matrix;
    Vec4 position;
    Vec4 step;
    Vec4 direction;
    Owner *owner;
    Object *shot;
    float range;
    float lift;

    if (object->fire_state != 1)
        return;
    owner = object->record->owner;
    func_080418(object, &matrix, 4);
    Copy4(&position, &matrix.position);
    if (owner->riding) {
        Copy3(&position, &owner->muzzle);
        Scale(&step, &owner->velocity, 0.02f);
        Add(&position, &step);
    } else {
        AddScaled(&position, &matrix.up, 0.4f);
        if (owner->mode == 1)
            position.y += 0.1f;
    }
    range = owner->range + 0.4000000357627869f;
    Copy3(&direction, &object->record->direction);
    lift = 0.09f / range;
    AddScaled3(&direction, &owner->target->axis, lift);
    direction.w = 0.0f;
    shot = func_142470(owner, object, &position, &direction, range, 1.0f);
    if (shot != 0) {
        shot->record->owner = owner;
        func_0242A8(4, owner->player)->ammo--;
    }
    object->fire_state = 2;
}
