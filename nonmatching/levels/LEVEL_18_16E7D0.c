/* USA LEVEL_18:0x16E7D0. Selects the nearest visible candidate in the
 * forward cone and updates the target marker. LEVEL_19 has related
 * bindings for the same scan.
 */
typedef struct { float x, y, z; } Vec3;
typedef struct { Vec3 xyz; float w; } Vec4;
typedef struct { Vec4 right, up, forward, position; } Basis;
typedef struct {
    char pad00[0x28];
    float marker_height;
    char pad2c[8];
} Pose;
typedef struct {
    char pad00[4];
    Pose *poses;
    char pad08[4];
    struct Actor *actors;
    char pad10[0x20];
    unsigned int count;
} Class;
typedef struct { char pad00[0xf4]; int player; } Owner;
typedef struct {
    Owner *owner;
    char pad04[8];
    struct Actor *selected;
    char marker[0x13d];
    unsigned char empty;
} State;
typedef struct Actor {
    Basis transform;
    Class *type;
    unsigned char pose;
    char pad45[0x13];
    State *state;
    char pad5c[8];
    unsigned int flags;
    char pad68[0x18];
} Actor;

typedef struct {
    char pad00[8];
    Class *type;
    Vec3 *local_position;
} Scan;
typedef struct { Vec3 a, b, delta; } Segment;

extern Scan D_002E5868[2];
extern void func_102DB8(Vec3 *, Basis *, const Vec3 *);
extern void func_0F94B0(Vec3 *, Vec3 *, Segment *);
extern int func_0F0D18(Segment *, int);
extern void func_068D70(void *, void *, int, int);

void func_16E7D0(Actor *obj, Actor *view)
{
    State *state = obj->state;
    Scan *group = D_002E5868;
    Scan *hit_group = 0;
    Actor *best = 0;
    Vec3 best_position;
    float best_distance = 0.0f;
    unsigned int i = 0;

    while (i < 2 && group->type) {
        Actor *a = group->type->actors;
        Actor *end = a + group->type->count;
        for (; a != end; ++a) {
            if ((a->flags & 0x407u) == 1) {
                Vec3 p;
                float x, z, len, viewlen, dot;
                if (group->local_position)
                    func_102DB8(&p, &a->transform, group->local_position);
                else
                    p = a->transform.position.xyz;
                x = a->transform.position.xyz.x - view->transform.position.xyz.x;
                z = a->transform.position.xyz.z - view->transform.position.xyz.z;
                dot = view->transform.forward.xyz.x * x + view->transform.forward.xyz.z * z;
                if (!(0.0f <= dot))
                    continue;
                len = x * x + z * z;
                if (!(0.0001f <= len && len <= 64.0f))
                    continue;
                viewlen = view->transform.forward.xyz.x * view->transform.forward.xyz.x +
                          view->transform.forward.xyz.z * view->transform.forward.xyz.z;
                if (0.0001f <= viewlen &&
                        0.9063f <= dot / (__builtin_sqrtf(len) * __builtin_sqrtf(viewlen)) &&
                        (!best || !(best_distance <= len))) {
                    Vec3 probe;
                    Segment segment;
                    probe.x = p.x + a->transform.up.xyz.x * 0.3f;
                    probe.y = p.y + a->transform.up.xyz.y * 0.3f;
                    probe.z = p.z + a->transform.up.xyz.z * 0.3f;
                    func_0F94B0(&obj->transform.position.xyz, &probe, &segment);
                    if (func_0F0D18(&segment, 0) < 0) {
                        best = a;
                        best_distance = len;
                        best_position = p;
                        hit_group = group;
                    }
                }
            }
        }
        ++group;
        ++i;
    }

    if (!best) {
        state->selected = 0;
        state->empty = 1;
    } else {
        if (!hit_group->local_position) {
            float height = best->type->poses[best->pose].marker_height;
            Vec3 p;
            p.x = best->transform.position.xyz.x + best->transform.up.xyz.x * height;
            p.y = best->transform.position.xyz.y + best->transform.up.xyz.y * height;
            p.z = best->transform.position.xyz.z + best->transform.up.xyz.z * height;
            func_068D70(state->marker, &p, state->owner->player - 1, 0x3e800);
        } else {
            func_068D70(state->marker, &best_position, state->owner->player - 1, 0x3e800);
        }
        state->selected = best;
    }
}

/* Local comparison with gnu-ee-trial-divpad.
 * LEVEL_18 988/1056 bytes, 258 differing words, first at +0x0.
 * LEVEL_19 988/1056 bytes, 258 differing words, first at +0x0.
 * Reopening condition
 * Recover projection temporary lifetimes and the two sqrtf fallback branches
 * on both modules.
 */
