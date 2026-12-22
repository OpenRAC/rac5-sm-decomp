/* RAC5 role
 * Symbol: func_034100
 * Name: StepAlongPath
 * Kind: descriptive
 * Subsystem: Path walking / Movement
 * Confidence: high
 * Behavior: Moves an object one step along a path. It eases the speed toward
 *   the tuned speed with a spring, and passes the cursor on to the next or the
 *   previous rung when the object has crossed one. At the last rung, within
 *   reach of the end point, it places the object there and returns 0.
 *   Otherwise it adds the step to the position, keeps the object inside the
 *   path, turns it toward the current target point and returns 4 when the
 *   ground test fails, 2 when the path side stopped it, or 1 for a normal
 *   step.
 * Evidence: func_034A20 restarts the cursor between the two path sides,
 *   func_0355F8 and func_035658 are the side tests of a rung, func_035200 and
 *   func_0350F8 keep a point inside a segment, func_0359C8 bends the direction
 *   around obstacles and func_013A90 turns the heading. The meaning of the
 *   flag bits is known only from their use here.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x034100; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x034100 */
typedef struct {
    float x, z;
} Vec2;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad00[4];
    Vec4 *points;
    char pad08[0xC];
    unsigned short count;
} Path;

typedef struct {
    char pad00[0x18];
} Rung;

typedef struct {
    Vec2 current;
    Vec2 start;
    float turnX;
    float turnZ;
    Path *path;
    Path *opposite;
    float speed;
    float acceleration;
    Rung *rungs;
    unsigned char index;
    unsigned char goal;
    char pad2E[2];
    void *obstacles;
} Cursor;

typedef struct {
    Vec4 side;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Object;

typedef struct {
    float stiffness;
    float damping;
    float limit;
} Spring;

typedef struct {
    Spring drive;
    Spring turn;
    float speed;
    float reach;
} Travel;

extern float D_00203F1C;

extern float sqrtf(float x);
extern void func_013A90(Object *object, float *turnX, float *turnZ, float *target, float *spring);
extern int func_014C20(void *position, void *out, int hit, float radius);
extern void func_034A20(Cursor *cursor, Vec4 *target, int flags);
extern int func_035090(Cursor *cursor);
extern int func_0350F8(Cursor *cursor, Vec4 *position, unsigned char index);
extern int func_035200(Cursor *cursor, Vec4 *position, unsigned char index);
extern int func_0355F8(Vec4 *point, Rung *rung, Vec4 *position);
extern int func_035658(Vec4 *point, Rung *rung, Vec4 *position);
extern int func_0359C8(void *obstacles, Vec3 *direction, Vec4 *position, Cursor *cursor);

static __inline__ int *Min(int *a, int *b)
{
    return (*a < *b) ? a : b;
}

static __inline__ void StepSpring(float *pos, float *vel, float target, Spring *s)
{
    float stiffness = s->stiffness;
    float damping = s->damping;
    float limit = s->limit;
    int most = 2;
    int wanted = (int)(D_00203F1C * 59.998802f);
    int steps = *Min(&wanted, &most);

    if (steps > 0) {
        do {
            *vel = (target - *pos) * stiffness - *vel * damping;
            if (*vel > limit) {
                *vel = limit;
            } else if (*vel < -limit) {
                *vel = -limit;
            }
            *pos += *vel;
        } while (--steps != 0);
    }
}

static __inline__ void Copy(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void Scale(Vec3 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void Add(Vec3 *d, const Vec3 *s)
{
    d->x += s->x;
    d->y += s->y;
    d->z += s->z;
}

static __inline__ void Flatten(Vec2 *d, const Vec4 *s)
{
    d->x = s->x;
    d->z = s->z;
}

static __inline__ void Place(Vec4 *d, const Vec2 *s)
{
    d->x = s->x;
    d->z = s->z;
}

static __inline__ void SetFlat(Vec3 *d, const Vec2 *a, const Vec4 *b)
{
    d->x = a->x - b->x;
    d->y = 0.0f;
    d->z = a->z - b->z;
}

static __inline__ float FlatLength(const Vec3 *v)
{
    return sqrtf(v->x * v->x + v->z * v->z);
}

static __inline__ int IsZero(float value)
{
    return __builtin_fabsf(value) <= 1e-05f;
}

int func_034100(Cursor *cursor, Object *object, Travel *travel, unsigned int flags, int hit)
{
    Vec3 step;
    Vec3 toward;
    float distance;
    float reach;
    unsigned char arrived;
    int inside;

    StepSpring(&cursor->speed, &cursor->acceleration, travel->speed, &travel->drive);
    if (!(flags & 0x20))
        Copy(&step, (Vec3 *)&object->forward);
    else
        Copy(&step, (Vec3 *)&object->side);
    Scale(&step, cursor->speed);
    SetFlat(&toward, &cursor->current, &object->position);
    distance = FlatLength(&toward);
    reach = sqrtf(step.x * step.x + step.z * step.z);
    if (cursor->goal != cursor->index) {
        if (!(flags & 0x10) || !func_035090(cursor)) {
            if (cursor->index < cursor->goal) {
                unsigned char next = cursor->index + 1;

                if (func_0355F8(&cursor->path->points[next], &cursor->rungs[next], &object->position)) {
                    cursor->index++;
                    func_034A20(cursor, &object->position, flags);
                }
            } else {
                if (func_035658(&cursor->path->points[cursor->index], &cursor->rungs[cursor->index], &object->position)) {
                    cursor->index--;
                    func_034A20(cursor, &object->position, flags);
                }
            }
        } else {
            if (cursor->goal > cursor->index) {
                if (func_035658(&cursor->path->points[cursor->index], &cursor->rungs[cursor->index], &object->position)) {
                    cursor->index = cursor->index - 1 < 0 ? cursor->path->count - 1 : cursor->index - 1;
                    func_034A20(cursor, &object->position, flags);
                }
            } else {
                char next = cursor->index + 1 < cursor->path->count - 1 ? cursor->index + 1 : 0;

                if (func_0355F8(&cursor->path->points[cursor->index], &cursor->rungs[cursor->index], &object->position)) {
                    cursor->index = next;
                    func_034A20(cursor, &object->position, flags);
                }
            }
        }
    } else if (distance <= reach + travel->reach) {
        Vec2 saved;

        Flatten(&saved, &object->position);
        Place(&object->position, &cursor->current);
        func_035200(cursor, &object->position, cursor->index);
        if (!(flags & 4) && !func_014C20(&object->position, 0, hit, 0.4f))
            Place(&object->position, &saved);
        return 0;
    }
    Add((Vec3 *)&object->position, &step);
    inside = func_0350F8(cursor, &object->position, cursor->index);
    if (!(flags & 8)) {
        arrived = IsZero(distance);
        if (!arrived) {
            float scale = 1.0f / distance;

            toward.x *= scale;
            toward.z *= scale;
            if (cursor->obstacles)
                func_0359C8(cursor->obstacles, &toward, &object->position, cursor);
            func_013A90(object, &cursor->turnX, &cursor->turnZ, &toward.x, &travel->turn.stiffness);
        }
    }
    if (!(flags & 4) && !func_014C20(&object->position, 0, hit, 0.4f))
        return 4;
    return inside ? 2 : 1;
}
