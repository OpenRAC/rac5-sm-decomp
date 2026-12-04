/* USA LEVEL_08.REL 0x1F3F38.
 * Profile pinned linked 724/732 bytes.
 * 164 differing words, starting at +0x20.
 * Next trial. Check the paired endpoint construction and registry-loop source
 * form against accepted controls. Keep the single zero word after the retail body
 * outside C ownership.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float m[16];
} Mat4;

typedef struct {
    char pad0[0x0C];
    int shape_a, shape_b, shape_c;
    char pad18[0x1C];
} Shape;

typedef struct {
    char pad0[4];
    Shape *shapes;
    char pad8[0x37];
    unsigned char wide;
} Description;

typedef struct Actor Actor;

typedef union {
    int offset;
    Actor *actor;
} ObjectLink;

typedef struct {
    float half_period;
    ObjectLink partner;
    float blade_speed;
} Settings;

typedef struct {
    unsigned short handle;
    unsigned char mode;
    unsigned char registered_kind;
    Actor *target;
    float point_a[3];
    float point_b[3];
    unsigned char kind;
    char pad21;
    unsigned short extra_flags;
} Segment;

typedef struct {
    Actor *blade;
    int remaining;
    Segment segment;
    int step;
    int phase;
} ThresherState;

struct Actor {
    Mat4 transform;
    Description *description;
    unsigned char shape_index;
    unsigned char mode;
    char pad46[0x0E];
    Settings *settings;
    ThresherState *state;
    char pad5c[8];
    unsigned int flags;
    char pad68[8];
    float scale;
    char pad74[2];
    unsigned char light_a, light_b;
};

typedef struct {
    char pad0[0x24];
    unsigned int type;
    char pad28[0x1C];
} Class;

typedef struct {
    char pad0[0x34];
    Class *classes;
    unsigned int count;
} ClassTable;

typedef struct {
    char pad0[0x68];
} WorldPool;

extern ClassTable *D_0024FC50;
extern char *D_0024FC54;
extern Vec3 D_00276CE0;
extern WorldPool D_0027E978[];
extern Actor *func_0844E0(Class *, unsigned int, Actor *, int);
extern void func_137108(Vec3 *, Mat4 *, Vec3 *);
extern void func_013450(Segment *, Actor *, int, int);
extern void func_09D190(WorldPool *, Segment *, float *, float *, unsigned int);

int func_1F3F38(Actor *actor)
{
    Settings *settings = actor->settings;
    ThresherState *state = actor->state;
    Actor *partner, *target;
    Class *class = 0;
    unsigned int i;
    unsigned int original_flags, flags;
    Description *description;
    Shape *shape;
    float a[3], b[3];

    settings->half_period = (float)(int)(settings->half_period * 30.0f);
    actor->scale = 1.0f;
    state->remaining = 0;
    actor->light_b = 50;
    actor->light_a = 50;
    settings->blade_speed = (settings->blade_speed * 3.1415927f / 180.0f) * 0.033333335f;
    if (!settings->partner.offset) {
        return 0;
    }
    partner = (Actor *)(D_0024FC54 + settings->partner.offset);
    if (partner->description == 0) {
        settings->partner.actor = 0;
        return 0;
    }
    settings->partner.actor = partner;

    for (i = 0; i < D_0024FC50->count; ++i) {
        if (D_0024FC50->classes[i].type == 0x5EB111E6) {
            class = &D_0024FC50->classes[i];
            break;
        }
    }
    state->blade = class ? func_0844E0(class, 0x01AA0D76, actor, 0xFF) : 0;
    if (state->blade == 0) {
        return 0;
    }
    state->blade->light_a = 50;
    state->blade->light_b = 50;
    if (state->blade == 0) {
        return 0;
    }

    func_137108((Vec3 *)&state->blade->transform.m[12], &actor->transform, &D_00276CE0);
    func_013450(&state->segment, actor, 2, 0x10);
    target = state->segment.target;
    for (i = 0; i < 3; ++i) {
        a[i] = state->segment.point_a[i] + target->transform.m[12 + i];
        b[i] = state->segment.point_b[i] + target->transform.m[12 + i];
    }
    original_flags = target->flags;
    flags = (original_flags & 0x1420) | 1;
    description = target->description;
    shape = &description->shapes[target->shape_index];
    if (shape->shape_a) {
        flags |= 0x80;
    }
    if (shape->shape_b) {
        flags |= 0x100;
    }
    if (shape->shape_c) {
        flags |= 0x200;
    }
    state->segment.registered_kind = state->segment.kind;
    if (description->wide == 1) {
        flags |= 0x800;
    }
    if (original_flags & 8) {
        flags |= 0x400;
    }
    func_09D190(&D_0027E978[state->segment.kind], &state->segment,
                a, b, flags | state->segment.extra_flags);
    actor->mode = 0;
    state->phase = 0;
    state->step = 0;
    return 1;
}
