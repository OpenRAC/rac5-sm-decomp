/* RAC5 role
 * Symbol: func_050A98
 * Name: MoveObjectWithWind
 * Kind: descriptive
 * Subsystem: Particles / Wind
 * Confidence: medium
 * Behavior: Stores the given vector times a factor as the velocity of the
 *   object. While the global scale is not negative, multiplies the velocity by
 *   it, adds the wind scaled by it to the position and counts a frame counter
 *   down, switching the scale off at zero; otherwise adds the plain wind.
 *   While a second counter is positive, adds a fixed drift vector and counts
 *   it down to -1. Finally adds the velocity to the position, sets its fourth
 *   component to 1 and clears the word at 0x1C0.
 * Evidence: D_001810A8 holds the direction at 0x10 and a multiplier at
 *   0x128, D_0014954C is the scale, D_00149550 and D_00149554 the counters and
 *   D_00181268 the drift. Reading them as wind is inferred from the way they
 *   are added to the position.
 * Scope: SCUS_976.15, LEVEL_21.REL + 0x050A98; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_21.REL:0x050A98 */
typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Wind {
    char pad_00[0x10];
    Vec3 dir;
    char pad_1C[0x10C];
    float speed;
} Wind;

typedef struct Obj {
    char pad_00[0x30];
    Vec3 pos;
    float w;
    char pad_40[0x174];
    Vec3 vel;
    int w1C0;
} Obj;

extern float D_0014954C[1];
extern int D_00149550[1];
extern int D_00149554[1];
extern Wind D_001810A8;
extern Vec3 D_00181268;

static __inline__ void Mul3(Vec3 *out, Vec3 *a, float k)
{
    out->x = k * a->x;
    out->y = k * a->y;
    out->z = k * a->z;
}

static __inline__ void Scale3(Vec3 *v, float k)
{
    v->x = v->x * k;
    v->y = v->y * k;
    v->z = v->z * k;
}

static __inline__ void Add3(Vec3 *v, Vec3 *a)
{
    v->x = v->x + a->x;
    v->y = v->y + a->y;
    v->z = v->z + a->z;
}

static __inline__ void AddMul3(Vec3 *v, Vec3 *a, float k)
{
    v->x = v->x + a->x * k;
    v->y = v->y + a->y * k;
    v->z = v->z + a->z * k;
}

void func_050A98(Obj *o, Vec3 *v, float s)
{
    Mul3(&o->vel, v, s);
    if (D_0014954C[0] >= 0.0f) {
        Scale3(&o->vel, D_0014954C[0]);
        AddMul3(&o->pos, &D_001810A8.dir, D_0014954C[0] * D_001810A8.speed);
        D_00149550[0]--;
        if (D_00149550[0] <= 0)
            D_0014954C[0] = -1.0f;
    } else {
        AddMul3(&o->pos, &D_001810A8.dir, D_001810A8.speed);
    }
    if ((float)D_00149554[0] > 0.0f) {
        Add3(&o->pos, &D_00181268);
        D_00149554[0]--;
        if ((float)D_00149554[0] <= 0.0f)
            D_00149554[0] = -1;
    }
    o->w1C0 = 0;
    Add3(&o->pos, &o->vel);
    o->w = 1.0f;
}
