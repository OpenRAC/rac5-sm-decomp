/* RAC5 role
 * Symbol: func_161898
 * Name: ThrowAmmoPickup
 * Kind: descriptive
 * Subsystem: Pickups / Ammo
 * Confidence: high
 * Behavior: Throws an ammo pickup. For a fresh throw it tries up to ten
 *   random velocities, with the quadrant taken from a counter, and accepts the
 *   first whose path ends on a surface with an upward normal of at least 0.7;
 *   it stores the drop height, enters state 1 and returns 1. If none fits, or
 *   for a rebound, where the velocity is scaled by the stored factor, it
 *   measures the floor below: less than 3.5 units away gives state 1 and
 *   result 1, otherwise state 2 and result 0.
 * Evidence: func_01F3B0 sweeps a sphere against the world and func_01DE00
 *   returns the depth below a point; the caller LEVEL_01_19B3E0 is the state
 *   update of the ammo pickup and increments D_001B15CC before each throw. The
 *   vector D_001C89C8 is taken as the gravity.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x161898; 14 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x161898 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 normal;
    int unk_0C;
    int unk_10;
    int unk_14;
} Surface;

typedef struct {
    Vec3 velocity_00;
    float bounce_0C;
    float drop_10;
} Throw;

typedef struct {
    char pad_00[0x30];
    Vec3 pos_30;
    char pad_3C[0x45 - 0x3C];
    unsigned char state_45;
    char pad_46[0x54 - 0x46];
    Throw *throw_54;
    int *timer_58;
    char pad_5C[0x70 - 0x5C];
    int frames_70;
} Pickup;

extern unsigned int D_001B15CC[1];
extern Vec3 D_001C89C8;
extern float D_001CF704;

extern int rand(void);
extern int func_01F3B0(float *time, Vec3 *point, Surface *surface, Vec3 *pos, Vec3 *velocity, Vec3 *gravity, int include, int exclude, float radius, float limit);
extern int func_01DE00(float depth, float *out, Surface *surface, Vec3 *pos, int include, int exclude);

static __inline__ void Copy(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void Set(Vec3 *d, float x, float y, float z)
{
    d->x = x;
    d->y = y;
    d->z = z;
}

static __inline__ void Scale(Vec3 *v, float s)
{
    Set(v, v->x * s, v->y * s, v->z * s);
}

static __inline__ float Random(float a, float b)
{
    return a + (b - a) * ((float)rand() * 4.656613e-10f);
}

static __inline__ int FindFloor(Pickup *o, Throw *t)
{
    Vec3 point;
    Surface surface;

    Copy(&point, &o->pos_30);
    point.y += 0.2f;
    return (unsigned char)func_01DE00(point.y - D_001CF704, &t->drop_10, &surface, &point, 0x29, 0);
}

int func_161898(Pickup *o, int fresh)
{
    Throw *t = o->throw_54;
    int *timer = o->timer_58;

    if (fresh) {
        int i;

        for (i = 0; i < 10; i++) {
            Vec3 point;
            Surface surface;
            Vec3 gravity;
            float time;
            unsigned int quadrant;

            t->velocity_00.y = Random(4.0f, 2.0f);
            t->velocity_00.x = Random(1.0f, 2.5f);
            t->velocity_00.z = Random(1.0f, 2.5f);
            quadrant = D_001B15CC[0] & 3;
            if (quadrant == 1 || quadrant == 2)
                t->velocity_00.x = -t->velocity_00.x;
            if (quadrant == 2 || quadrant == 3)
                t->velocity_00.z = -t->velocity_00.z;
            gravity = D_001C89C8;
            if (func_01F3B0(&time, &point, &surface, &o->pos_30, &t->velocity_00, &gravity, 0x4028, 0x4000, 0.0f, 2.0f) && surface.normal.y >= 0.7f) {
                t->drop_10 = o->pos_30.y - point.y;
                o->state_45 = 1;
                *timer = 0;
                return 1;
            }
        }
    } else {
        Scale(&t->velocity_00, t->bounce_0C);
    }
    t->bounce_0C = 0.0f;
    t->drop_10 = 0.0f;
    o->frames_70 = 0;
    if (FindFloor(o, t)) {
        if (t->drop_10 < 3.5f) {
            t->drop_10 -= 0.2f;
            o->state_45 = 1;
            *timer = 0;
            return 1;
        }
    }
    *timer = 0;
    o->state_45 = 2;
    return 0;
}
