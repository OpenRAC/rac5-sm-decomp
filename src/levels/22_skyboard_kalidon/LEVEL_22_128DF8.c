/* RAC5 role
 * Symbol: func_128DF8
 * Name: FlyingCarLightweightPathed_Activate
 * Kind: descriptive
 * Subsystem: Objects / Flying cars
 * Confidence: high
 * Behavior: Activates a car that flies along a path. The path offset in the
 *   variables of the object becomes a pointer; without a path the function
 *   returns 0. The path length and the time per point give the speed, and the
 *   points give the centre and the radius of the path. The numbers of the
 *   enabled sounds, at most five, are looked up by their identifiers and
 *   collected in a list. Finally the state fields and one object flag are set
 *   and 1 is returned.
 * Evidence: The class callback table names this function
 *   FlyingCarLightweightPathed::activate. sqrtf measures the distances of
 *   neighbouring points, and func_074638 returns the index of an entry with a
 *   given identifier or -1. That the five entries are sounds is only assumed
 *   from their use; the unnamed fields are not established.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x128DF8; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x128DF8 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    int pad00;
    Vec4 *points;
    char pad08[0xC];
    unsigned short count;
} Path;

typedef struct {
    Path *path;
    float frames;
    int pad08;
    unsigned char closed;
    char pad0D[0x2B];
    unsigned int f38;
    unsigned char hasSoundA;
    unsigned char hasSoundB;
    unsigned char hasSoundC;
    unsigned char hasSoundD;
    unsigned char hasSoundE;
} Vars;

typedef struct {
    unsigned int target;
    int f04;
    float speed;
    Vec3 center;
    float radius;
    char sounds[16];
    int soundCount;
} State;

typedef struct {
    char pad00[0x54];
    Vars *vars;
    State *state;
    char pad5C[8];
    unsigned int flags;
    char pad68[0xF];
    unsigned char b77;
} Moby;

extern int D_00165D74;
extern float sqrtf(float x);
extern int func_074638(Moby *moby, int id);

static __inline__ int Resolve(Path **pointer)
{
    if (*pointer == 0)
        return 0;
    *pointer = (Path *)(D_00165D74 + (int)*pointer);
    return 1;
}

static __inline__ void Accumulate(Vec3 *sum, Vec4 *p)
{
    sum->x = sum->x + p->x;
    sum->y = sum->y + p->y;
    sum->z = sum->z + p->z;
}

static __inline__ void Scale(Vec3 *v, float k)
{
    v->x = v->x * k;
    v->y = v->y * k;
    v->z = v->z * k;
}

static __inline__ void Copy3(Vec3 *out, Vec3 *p)
{
    out->x = p->x;
    out->y = p->y;
    out->z = p->z;
}

static __inline__ float Distance(float *p, float *q)
{
    float dx = q[0] - p[0];
    float dy = q[1] - p[1];
    float dz = q[2] - p[2];
    float square = dx * dx + dy * dy + dz * dz;

    return sqrtf(square);
}

static __inline__ void AddSound(Moby *moby, State *state, int id)
{
    if ((state->sounds[state->soundCount] = func_074638(moby, id)) != -1)
        state->soundCount++;
}

int func_128DF8(Moby *moby)
{
    Vars *vars = moby->vars;
    State *state = moby->state;
    Path *path;
    Vec3 center;
    float length;
    float radius;
    float time;
    int i;

    if (!Resolve(&vars->path))
        return 0;
    path = vars->path;
    length = 0.0f;
    center.x = 0.0f;
    center.y = 0.0f;
    center.z = 0.0f;
    for (i = 0; i < path->count - 1; i++) {
        Accumulate(&center, &path->points[i]);
        length += Distance(&path->points[i].x, &path->points[i + 1].x);
    }
    Accumulate(&center, &path->points[path->count - 1]);
    if (vars->closed != 0) {
        length += Distance(&path->points[0].x, &path->points[path->count - 1].x);
        time = vars->frames * 0.03333333507180214f;
        state->speed = (path->count * time + time) / length;
    } else {
        state->speed = vars->frames * 0.03333333507180214f * path->count / length;
    }
    Scale(&center, 1.0f / path->count);
    Copy3(&state->center, &center);
    radius = 0.0f;
    for (i = 0; i < path->count - 1; i++) {
        float distance = Distance(&center.x, &path->points[i].x);

        if (distance > radius)
            radius = distance;
    }
    state->radius = radius;
    state->soundCount = 0;
    if (vars->hasSoundA)
        AddSound(moby, state, 0xC5231E85);
    if (vars->hasSoundB)
        AddSound(moby, state, 0xD200B95F);
    if (vars->hasSoundC)
        AddSound(moby, state, 0xA50789C9);
    if (vars->hasSoundD)
        AddSound(moby, state, 0x2F1E61FF);
    if (vars->hasSoundE)
        AddSound(moby, state, 0xAC1FC630);
    vars->f38 = vars->f38 >> 1;
    moby->b77 = 0;
    moby->flags |= 0x20;
    state->target = 0xFFFFFFFF;
    state->f04 = 1;
    return 1;
}
