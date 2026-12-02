/* USA LEVEL_06.REL 0x19A270.
 * Profile gnu-ee-trial-divpad linked 868/968 bytes.
 * 233 differing words, starting at +0x8.
 * Next trial. Resolve the segment-query and fallback helpers independently in
 * both modules and verify the LEVEL_06 tuning-table control. Then compare the hit
 * buffer and saved vector lifetimes using the proven module bindings.
 */

typedef struct Actor Actor;

typedef struct {
    float x, y, z;
} Vec3;

typedef int (*HitCallback)(Actor *, int, int, Vec3 *, Vec3 *, Actor *, float);

typedef struct {
    char pad0[0x20];
    HitCallback hit;
} Class;

typedef struct {
    unsigned short index;
    unsigned char pad2;
    unsigned char pool;
} Segment;

typedef struct {
    char pad0[8];
    unsigned short flags;
    char padA[6];
} SegmentPart;

typedef struct {
    char pad0[0x64];
    SegmentPart *parts;
} SegmentPool;

typedef struct {
    char pad0[8];
    Actor *fallback;
    Actor *ignored;
    float age;
    float timeout;
} State;

struct Actor {
    char pad0[0x20];
    Vec3 velocity;
    char pad2C[4];
    Vec3 position;
    char pad3C[4];
    Class *class;
    char pad44[0x10];
    State *state;
    Segment *segment;
};

extern Vec3 D_00206D08;
extern float D_00208C80[][4][4];
extern int D_00209670;
extern SegmentPool D_0021C478[];
extern void *memset(void *, int, unsigned int);
extern float sqrtf(float);
extern unsigned int func_01B1C8(Actor **, int, Vec3 *, Vec3 *,
                                int, int, int, int, float);
extern Actor *func_15DEA0(Actor *, Actor *, Vec3 *, Vec3 *);
extern int func_026840(void);

static inline void isolate_segment(Actor *ignored)
{
    if (ignored && ignored->segment->index != 0xFFFF) {
        Segment *segment = ignored->segment;
        D_0021C478[segment->pool].parts[segment->index].flags |= 8;
    }
}

static inline void restore_segment(Actor *ignored)
{
    if (ignored && ignored->segment->index != 0xFFFF) {
        Segment *segment = ignored->segment;
        D_0021C478[segment->pool].parts[segment->index].flags &= 0xFFF7;
    }
}

int func_19A270(Actor *actor)
{
    State *state = actor->state;
    Vec3 start, end, delta, direction;
    Actor *hits[10];
    Actor *target;
    Class *target_class;
    Vec3 *velocity;
    float length, length2, inverse;
    unsigned int count, i;
    int difficulty;

    start.x = actor->position.x + actor->velocity.x * -0.5f;
    end.x = actor->position.x + actor->velocity.x * 0.5f;
    start.y = actor->position.y + actor->velocity.y * -0.5f;
    start.z = actor->position.z + actor->velocity.z * -0.5f;
    end.y = actor->position.y + actor->velocity.y * 0.5f;
    end.z = actor->position.z + actor->velocity.z * 0.5f;
    memset(hits, 0, sizeof(hits));

    isolate_segment(state->ignored);
    delta.x = end.x - start.x;
    delta.y = end.y - start.y;
    delta.z = end.z - start.z;
    length2 = delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
    if (length2 < 2.384185791015625e-7f) {
        direction.y = D_00206D08.y;
        direction.x = D_00206D08.x;
        length = 0.0f;
        direction.z = D_00206D08.z;
    } else {
        length = sqrtf(length2);
        inverse = 1.0f / length;
        direction.x = inverse * delta.x;
        direction.y = inverse * delta.y;
        direction.z = inverse * delta.z;
    }
    count = func_01B1C8(hits, 10, &start, &direction, 0x129, 0x101, 0x3E, 1, length);
    restore_segment(state->ignored);

    for (i = 0; i < count; ++i) {
        target = hits[i];
        if (target != 0) {
            target_class = target->class;
            if (target_class->hit != 0) {
                velocity = &actor->velocity;
                goto hit;
            }
        }
    }
    if (state->fallback != 0) {
        target = func_15DEA0(state->fallback, state->ignored, &start, &end);
        if (target != 0) {
            target_class = target->class;
            velocity = 0;
            goto hit;
        }
    }
    if (state->timeout <= state->age || 45.0f <= state->age) {
        return 1;
    }
    return count != 0;

hit:
    difficulty = func_026840();
    target_class->hit(target, 1, 1, &actor->position, velocity, actor,
                      D_00208C80[D_00209670 - 1][difficulty + 2][1]);
    return 1;
}
