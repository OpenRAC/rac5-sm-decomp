/* RAC5 role
 * Symbol: func_177F88
 * Name: FlyAlongPath
 * Kind: descriptive
 * Subsystem: Weapons / Path flight
 * Confidence: high
 * Behavior: Flies a body along the points of a path. It takes the direction
 *   and distance from the body to the next point, moves the body along its up
 *   axis by the current speed, and turns that axis toward the direction with
 *   one spring per component, at most two steps per frame. It then rebuilds
 *   the forward and right axes, raises the speed by 0.0072 and advances to the
 *   next point when the distance was below 1. It does nothing after the last
 *   point.
 * Evidence: The path at 0x18 has its points at 4 and their number at 0x14;
 *   the index is at 0x30, the speed at 0x34 and the three spring speeds at
 *   0x38. D_0019AD24 times 60 gives the number of spring steps and D_001D83F8
 *   holds stiffness, damping and limit. The caller LEVEL_16:0x1775D8 was not
 *   studied.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x177F88; one complete USA placement
 */

/* LEVEL_16.REL:0x177F88 */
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
    char pad_00[4];
    Vec4 *points_04;
    char pad_08[0xC];
    unsigned short count_14;
} Path;

typedef struct {
    Vec4 right_00;
    Vec4 up_10;
    Vec4 dir_20;
    Vec4 pos_30;
} Body;

typedef struct {
    char pad_00[0xC];
    Body *body_0C;
    char pad_10[8];
    Path *path_18;
    char pad_1C[0x14];
    unsigned char next_30;
    char pad_31[3];
    float speed_34;
    Vec3 turn_38;
} Flight;

typedef struct {
    char pad_00[0x54];
    Flight *flight_54;
} Obj;

typedef struct {
    float stiffness;
    float damping;
    float limit;
} SpringSettings;

extern float D_0019AD24[1];
extern SpringSettings D_001D83F8;

extern float sqrtf(float x);

static __inline__ void CopyVec(Vec3 *out, Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Sub(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void AddScaled(Vec3 *out, Vec3 *a, Vec3 *b, float s)
{
    out->x = a->x + b->x * s;
    out->y = a->y + b->y * s;
    out->z = a->z + b->z * s;
}

static __inline__ void Cross(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ float Normalize(Vec3 *v)
{
    float sq = v->x * v->x + v->y * v->y + v->z * v->z;
    float len;
    float inv;

    if (sq < 2.3841858e-07f) {
        return 0.0f;
    }
    len = sqrtf(sq);
    inv = 1.0f / len;
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
    return len;
}

static __inline__ int *Min(int *a, int *b)
{
    return (*a < *b) ? a : b;
}

static __inline__ void StepSpring(float *pos, float *vel, float target, SpringSettings *s)
{
    float stiffness = s->stiffness;
    float damping = s->damping;
    float limit = s->limit;
    int most = 2;
    int wanted = (int)(D_0019AD24[0] * 59.998802f);
    int steps = *Min(&wanted, &most);
    int i;

    for (i = 0; i < steps; i++) {
        *vel = (target - *pos) * stiffness - *vel * damping;
        if (*vel > limit) {
            *vel = limit;
        } else if (*vel < -limit) {
            *vel = -limit;
        }
        *pos += *vel;
    }
}

static __inline__ void StepSpringVec(Vec3 *pos, Vec3 *vel, Vec3 *target, SpringSettings *s)
{
    StepSpring(&pos->x, &vel->x, target->x, s);
    StepSpring(&pos->y, &vel->y, target->y, s);
    StepSpring(&pos->z, &vel->z, target->z, s);
}

void func_177F88(Obj *o)
{
    Flight *f = o->flight_54;
    Body *b = f->body_0C;
    Path *path = f->path_18;
    unsigned int next = f->next_30;
    Vec3 point;
    Vec3 dir;
    float distance;

    if (next < path->count_14) {
        CopyVec(&point, (Vec3 *)&path->points_04[next]);
        Sub(&dir, &point, (Vec3 *)&b->pos_30);
        distance = Normalize(&dir);
        AddScaled((Vec3 *)&b->pos_30, (Vec3 *)&b->pos_30, (Vec3 *)&b->up_10, f->speed_34);
        StepSpringVec((Vec3 *)&b->up_10, &f->turn_38, &dir, &D_001D83F8);
        Cross((Vec3 *)&b->dir_20, (Vec3 *)&b->right_00, (Vec3 *)&b->up_10);
        Normalize((Vec3 *)&b->dir_20);
        Cross((Vec3 *)&b->right_00, (Vec3 *)&b->up_10, (Vec3 *)&b->dir_20);
        f->speed_34 += 0.007222223f;
        if (distance < 1.0f) {
            f->next_30++;
        }
    }
}
