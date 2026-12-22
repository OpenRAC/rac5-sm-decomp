/* RAC5 role
 * Symbol: func_1673D0
 * Name: ChooseStateByDistance
 * Kind: descriptive
 * Subsystem: Enemies / State choice
 * Confidence: medium
 * Behavior: Takes the unit vector and the distance from the position of the
 *   object to the global reference point. It first lets func_167540 react to
 *   the direction; if that did not act it requests state 7 when the distance
 *   is above 5 units and state 6 when it is below 2. Returns 1 when a state
 *   was requested and 0 otherwise.
 * Evidence: func_019938 copies the global vector a global vector, which
 *   other functions use as the player or camera point. LEVEL_10 0x167540 tests
 *   facing directions and requests state 9 with the same func_165CA0. The
 *   class of the object and the meaning of the states are not established.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x1673D0; one complete USA placement
 */

/* LEVEL_10.REL:0x1673D0 */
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
    char pad_00[0x30];
    Vec3 position;
} Object;

extern void func_019938(Vec4 *out);
extern int func_167540(Object *self, float distance, Vec4 *direction);
extern void func_165CA0(Object *self, int state);
extern float sqrtf(float x);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Subtract(Vec4 *d, const Vec3 *b)
{
    d->x -= b->x;
    d->y -= b->y;
    d->z -= b->z;
}

static __inline__ float Normalize(Vec4 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float scale;

    if (square < 2.384185791015625e-07f)
        return 0.0f;
    length = Sqrt(square);
    scale = 1.0f / length;
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
    return length;
}

static __inline__ float GetDirection(Vec4 *out, const Vec3 *position)
{
    func_019938(out);
    Subtract(out, position);
    return Normalize(out);
}

int func_1673D0(Object *self)
{
    Vec4 direction;
    float distance = GetDirection(&direction, &self->position);

    if (func_167540(self, distance, &direction))
        return 1;
    if (distance > 5.0f) {
        func_165CA0(self, 7);
        return 1;
    }
    if (distance < 2.0f) {
        func_165CA0(self, 6);
        return 1;
    }
    return 0;
}
