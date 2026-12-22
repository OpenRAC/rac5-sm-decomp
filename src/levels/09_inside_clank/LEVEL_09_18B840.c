/* RAC5 role
 * Symbol: func_18B840
 * Name: PickRandomTarget
 * Kind: inferred
 * Subsystem: Inside Clank / Object movement
 * Confidence: medium
 * Behavior: Chooses a new target for an object. It takes a random point in
 *   the volume of the state record, lets the helper objects of the state
 *   adjust it, and stores the x and z of the point at the start of the state.
 *   It also computes the horizontal offset from the object and tests it
 *   against a squared distance of 25, but the outcome only changes a local
 *   value and not the stored target.
 * Evidence: func_0818A8 returns a random point in an emitter shape and
 *   func_02F540 runs two optional helpers on a position. The object position
 *   is read at 0x30 and the state at 0x54. No caller was found, so what the
 *   target is used for is not established.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x18B840; one complete USA placement
 */

/* LEVEL_09.REL:0x18B840 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float z;
} Vec2;

typedef struct Emitter Emitter;

typedef struct {
    Vec2 target;
    char pad_08[8];
    Emitter *volume;
    char pad_14[4];
    char *helper;
} State;

typedef struct {
    char pad_00[0x30];
    Vec3 position;
    char pad_3C[0x18];
    State *state;
} Object;

extern void func_0818A8(Emitter *volume, Vec3 *out);
extern int func_02F540(State *state, float *position, int check);

static __inline__ void Subtract(Vec2 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->z = a->z - b->z;
}

static __inline__ void Copy(Vec2 *out, const Vec3 *a)
{
    out->x = a->x;
    out->z = a->z;
}

static __inline__ float LengthSquared(const Vec2 *v)
{
    return v->x * v->x + v->z * v->z;
}

static __inline__ int IsWithin(const Vec2 *v, float limit)
{
    return LengthSquared(v) <= limit;
}

void func_18B840(Object *object)
{
    State *state = object->state;
    Vec3 point;
    Vec2 offset;

    func_0818A8(state->volume, &point);
    func_02F540(state, &point.x, 0);
    Subtract(&offset, &point, &object->position);
    if ((unsigned char)IsWithin(&offset, 25.0f))
        Copy(&offset, &object->position);
    Copy(&state->target, &point);
}
