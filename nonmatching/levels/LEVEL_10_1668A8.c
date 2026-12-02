/* USA LEVEL_10.REL update for a beam node and its owning actor. */
/* The pinned GCC link first differs at +0x00. Revisit the per-case
 * lifetimes of the beam endpoints. Several calls share an emitted path.
 */
typedef struct Actor Actor;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    unsigned char reserved00[0x0c];
    int has_primary, has_secondary, has_tertiary;
    unsigned char reserved18[0x1c];
} StyleEntry;

typedef struct {
    unsigned char reserved00[4];
    StyleEntry *entries;
    unsigned char reserved08[0x37];
    unsigned char style;
} ActorType;

typedef struct {
    unsigned short slot;
    unsigned char reserved02;
    unsigned char current_pool;
    Actor *owner;
    Vec3 low, high;
    unsigned char pool;
    unsigned char reserved21;
    unsigned short style;
    unsigned char reserved24[0x58];
    Vec3 destination;
    Vec3 target;
    unsigned char reserved94[0x6c];
    Actor *linked;
    float timer104, timer108;
    float motion;
} BeamState;

typedef struct {
    float x, z;
    float velocity_x, velocity_z;
    unsigned char reserved10[0x0c];
    float step;
} BeamControl;

struct Actor {
    unsigned char reserved00[0x20];
    Vec3 forward;
    unsigned char reserved2c[4];
    Vec3 position;
    unsigned char reserved3c[4];
    ActorType *type;
    unsigned char model, state;
    unsigned char reserved46[0x0e];
    BeamControl *control;
    BeamState *beam;
    unsigned char reserved5c[8];
    unsigned int flags, color;
};

typedef struct {
    unsigned char bytes[0x68];
} BeamPool;

extern BeamPool D_00238AF8[];
extern float D_002167C0;
extern float D_00229320[], D_00229350[], D_0022935C[], D_00229380[];
extern int D_00218318;

extern void func_02FD88(float, char *, char *, float *, unsigned long);
extern float func_0134B0(int, int, int, int);
extern void func_013620(Actor *, float *, float *, float *, float *);
extern void func_167668(Actor *);
extern void func_019938(Vec4 *);
extern char *func_019978(void);
extern int func_030D70(BeamControl *, float *, int);
extern void func_095BC8(BeamPool *, unsigned int);
extern void func_0955E0(BeamPool *, BeamState *, Vec3 *, Vec3 *, unsigned int);
extern void func_074618(char *, int);
extern float sqrtf(float);

static inline void register_beam(BeamState *beam)
{
    Actor *owner = beam->owner;
    ActorType *type = owner->type;
    StyleEntry *entry = &type->entries[owner->model];
    Vec3 low, high;
    unsigned int owner_flags, style, pool;

    low.x = beam->low.x + owner->position.x;
    low.y = beam->low.y + owner->position.y;
    low.z = beam->low.z + owner->position.z;
    high.x = beam->high.x + owner->position.x;
    high.y = beam->high.y + owner->position.y;
    high.z = beam->high.z + owner->position.z;
    owner_flags = owner->flags;
    style = (owner_flags & 0x1420U) | 1U;
    if (entry->has_primary)
        style |= 0x80U;
    if (entry->has_secondary)
        style |= 0x100U;
    if (entry->has_tertiary)
        style |= 0x200U;
    if (type->style == 1)
        style |= 0x800U;
    if (owner_flags & 8)
        style |= 0x400U;
    style |= beam->style;
    pool = beam->pool;
    if (beam->slot != 0xffff) {
        func_095BC8(&D_00238AF8[beam->current_pool], beam->slot);
        beam->slot = 0xffff;
    }
    beam->current_pool = pool;
    func_0955E0(&D_00238AF8[pool], beam, &low, &high, style);
}

void func_1668A8(Actor *actor)
{
    BeamState *beam = actor->beam;
    BeamControl *control = actor->control;
    Vec4 point;
    Vec3 displacement;
    Actor *linked;

    if (0.0f <= beam->timer104)
        beam->timer104 -= 1.0f;
    if (0.0f <= beam->timer108)
        beam->timer108 -= 1.0f;
    linked = beam->linked;
    if (linked)
        linked->flags = (linked->flags & ~0x20U) | (((actor->flags >> 9) ^ 1U) & 1U) << 5;

    switch (actor->state) {
    case 2:
    case 3:
    case 5:
        beam->motion = func_0134B0((int)actor, (int)&control->velocity_x,
                                   (int)&control->velocity_z, (int)D_0022935C);
        break;
    case 1:
        func_02FD88(D_002167C0, (char *)control, (char *)actor, D_00229320, 2);
        register_beam(beam);
        break;
    case 4:
        beam->motion = func_0134B0((int)actor, (int)&control->velocity_x,
                                   (int)&control->velocity_z, (int)D_0022935C);
        func_167668(actor);
        break;
    case 7:
        func_019938(&point);
        func_030D70(control, &point.x, 0);
        control->x = point.x;
        control->z = point.z;
        func_02FD88(D_002167C0, (char *)control, (char *)actor, D_00229350, 0);
        register_beam(beam);
        break;
    case 6: {
        const Vec3 *direction = (const Vec3 *)func_019978();
        float step;

        func_019938(&point);
        if (0.0f < (actor->position.x - point.x) * direction->x +
                   (actor->position.z - point.z) * direction->z)
            step = 10.0f;
        else
            step = -10.0f;
        point.x += direction->x * step;
        point.y += direction->y * step;
        point.z += direction->z * step;
        func_030D70(control, &point.x, 0);
        control->x = point.x;
        control->z = point.z;
        func_02FD88(D_002167C0, (char *)control, (char *)actor, D_00229350, 0);
        register_beam(beam);
        break;
    }
    case 8:
        control->step -= 0.022222225f;
        if (0.0f < control->step) {
            actor->position.x += actor->forward.x * control->step;
            actor->position.y += actor->forward.y * control->step;
            actor->position.z += actor->forward.z * control->step;
        }
        register_beam(beam);
        break;
    case 9: {
        float length, offset, inverse_length;

        displacement.x = beam->destination.x - actor->position.x;
        displacement.y = beam->destination.y - actor->position.y;
        displacement.z = beam->destination.z - actor->position.z;
        length = displacement.x * displacement.x + displacement.y * displacement.y +
                 displacement.z * displacement.z;
        if (length < 2.3841858e-7f) {
            length = 0.0f;
        } else {
            length = sqrtf(length);
            inverse_length = 1.0f / length;
            displacement.x *= inverse_length;
            displacement.y *= inverse_length;
            displacement.z *= inverse_length;
        }
        offset = length < 0.40000004f ? length : 0.40000004f;
        actor->position.x += displacement.x * offset;
        actor->position.y += displacement.y * offset;
        actor->position.z += displacement.z * offset;
        register_beam(beam);
        break;
    }
    case 10:
        func_013620(actor, &control->velocity_x, &control->velocity_z,
                    &beam->target.x, D_00229380);
        break;
    case 12:
        func_074618((char *)actor, D_00218318);
        if (!(actor->flags & 6) && beam->linked) {
            beam->linked->flags |= 0x40U;
            beam->linked->color = actor->color;
        }
        break;
    case 11:
    default:
        break;
    }
}
