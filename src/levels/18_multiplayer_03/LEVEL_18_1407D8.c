/* RAC5 role
 * Symbol: func_1407D8
 * Name: BuildBurstRays
 * Kind: descriptive
 * Subsystem: Effects / Ray burst
 * Confidence: high
 * Behavior: Fills the ray table of an effect. It takes the unit axis from
 *   the object to the camera and a unit vector perpendicular to it. Three main
 *   rays are placed around the axis 120 degrees apart with a random deviation
 *   of 10 degrees, each with a random length factor between 0.3 and 0.6. From
 *   every main ray three more directions follow, each turned by a random angle
 *   against the previous one; the sign is chosen so that the bends do not add
 *   up, and the last one is longer.
 * Evidence: func_000E40 returns the active camera and D_001CE200 is used
 *   when there is none, func_101DB0 builds a rotation about an axis and
 *   func_102DB8 applies it. The tables of 18 lengths and 18 directions leave
 *   the last two entries of each group of six unused here. What draws the rays
 *   is not checked.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x1407D8; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x1407D8 */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Mtx {
    float m[16];
} Mtx;

typedef struct Camera {
    char pad00[0x10];
    Vec3 up;
    char pad1C[0x14];
    Vec3 pos;
} Camera;

typedef struct Burst {
    float length[18];
    char pad48[0x18];
    Vec3 ray[18];
} Burst;

typedef struct Obj {
    char pad00[0x30];
    Vec3 pos;
    char pad3C[0x1C];
    Burst *burst;
} Obj;

extern Camera D_001CE200;

extern float sqrtf(float x);
extern int rand(void);
extern Camera *func_000E40(void);
extern void func_101DB0(Mtx *out, float x, float y, float z, float angle);
extern void func_102DB8(Vec3 *out, Mtx *m, Vec3 *in);

static inline float Vary(float base, float spread)
{
    return base + spread * ((float)rand() * 4.656612873077393e-10f);
}

static inline void Copy(Vec3 *out, Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void Sub(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline void Cross(Vec3 *o, Vec3 *a, Vec3 *b)
{
    o->x = a->y * b->z - a->z * b->y;
    o->y = a->z * b->x - a->x * b->z;
    o->z = a->x * b->y - a->y * b->x;
}

static inline void Normalize(Vec3 *v)
{
    float len = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(len < 2.3841858e-7f)) {
        float inv = 1.0f / sqrtf(len);

        v->x *= inv;
        v->y *= inv;
        v->z *= inv;
    }
}

void func_1407D8(Obj *obj)
{
    Mtx turn;
    Vec3 axis;
    Vec3 main;
    Vec3 tip;
    Camera *camera;
    Burst *burst;
    float angle;
    float total;
    unsigned int i;
    unsigned int j;

    camera = func_000E40() ? func_000E40() : &D_001CE200;
    burst = obj->burst;
    Sub(&axis, &camera->pos, &obj->pos);
    Normalize(&axis);
    Cross(&main, &camera->up, &axis);
    Normalize(&main);
    for (i = 0; i < 3; i++) {
        total = 0.0f;
        angle = Vary(-0.17453294f, 0.34906587f);
        func_101DB0(&turn, axis.x, axis.y, axis.z, angle + 2.0943952f);
        func_102DB8(&main, &turn, &main);
        Copy(&burst->ray[i * 6], &main);
        burst->length[i * 6] = Vary(0.3f, 0.3f);
        Copy(&tip, &main);
        for (j = 1; j < 4; j++) {
            if (j == 1)
                angle = Vary(-2.3561945f, 4.712389f);
            else
                angle = Vary(-1.0471976f, 2.0943952f);
            if ((total > 0.0f && angle > 0.0f) || (total < 0.0f && angle < 0.0f))
                angle = -angle;
            func_101DB0(&turn, axis.x, axis.y, axis.z, angle);
            func_102DB8(&tip, &turn, &tip);
            Copy(&burst->ray[i * 6 + j], &tip);
            if (j < 3)
                burst->length[i * 6 + j] = Vary(0.3f, 0.3f);
            else
                burst->length[i * 6 + j] = Vary(0.4f, 0.4f);
            total += angle;
        }
    }
}
