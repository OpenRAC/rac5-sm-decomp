/* RAC5 role
 * Symbol: func_1BB090
 * Name: FindNearestActorInFront
 * Kind: descriptive
 * Subsystem: Actors / Target search
 * Confidence: high
 * Behavior: Looks up the actor class with signature 0xCDE706C1 in the
 *   level's class table and walks its actors. Skipping inactive actors, the
 *   ignored one and those refused by func_1EEFF8, it keeps the nearest one
 *   whose direction from the given point is less than 75 degrees from the
 *   given direction; returns that actor or 0.
 * Evidence: func_134CE0 computes the dot product and lengths of two vectors,
 *   and its result is compared with 1.309, which is 75 degrees in radians. The
 *   second acceptance test on the angle can hardly be true with the recorded
 *   signs; its purpose is unknown.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1BB090; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x1BB090 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad_00[0x30];
    Vec3 position;
    char pad_3C[0x64 - 0x3C];
    unsigned int flags;
    char pad_68[0x80 - 0x68];
} Actor;

typedef struct {
    char pad_00[0xC];
    Actor *actors;
    char pad_10[0x24 - 0x10];
    unsigned int signature;
    char pad_28[0x30 - 0x28];
    int count;
    char pad_34[0x44 - 0x34];
} ActorClass;

typedef struct {
    char pad_00[0x34];
    ActorClass *classes;
    unsigned int count;
} Level;

extern Level *D_0024FC50;

extern int func_1EEFF8(const Actor *actor);
extern float func_134CE0(const Vec3 *a, const Vec3 *b, int normalized);

static __inline__ ActorClass *FindClass(unsigned int signature)
{
    unsigned int i;

    for (i = 0; i < D_0024FC50->count; i++) {
        if (D_0024FC50->classes[i].signature == signature)
            return &D_0024FC50->classes[i];
    }
    return 0;
}

static __inline__ void Subtract(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float LengthSquared(const Vec3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

Actor *func_1BB090(const Vec3 *origin, const Vec3 *direction, const Actor *ignored)
{
    ActorClass *cls = FindClass(0xCDE706C1);
    Actor *best = 0;
    float best_distance = 1e30f;
    float best_angle = 1e30f;
    Actor *actor;
    Actor *end;

    if (cls) {
        end = cls->actors + cls->count;
        for (actor = cls->actors; actor != end; actor++) {
            Vec3 offset;
            float angle;
            float distance;

            if (!(actor->flags & 1))
                continue;
            if (actor == ignored)
                continue;
            if (!func_1EEFF8(actor))
                continue;
            Subtract(&offset, &actor->position, origin);
            angle = func_134CE0(&offset, direction, 0);
            if (angle >= 1.308997f)
                continue;
            distance = LengthSquared(&offset);
            if (best == 0 || distance < best_distance) {
                best_angle = angle;
                best_distance = distance;
                best = actor;
            } else if (angle < best_angle && distance + 0.25f < best_distance && best_distance < distance - 0.25f) {
                best_angle = angle;
                best_distance = distance;
                best = actor;
            }
        }
    }
    return best;
}
