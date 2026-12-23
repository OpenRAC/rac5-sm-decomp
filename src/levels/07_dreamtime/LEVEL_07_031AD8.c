/* RAC5 role
 * Symbol: func_031AD8
 * Name: ComputePathPairBounds
 * Kind: descriptive
 * Subsystem: Collision / Object bounds
 * Confidence: high
 * Behavior: Computes the smallest and the largest corner of the box around
 *   two point lists of an object. The box is widened on all sides by the
 *   distance between the object position and its fetched center. Returns 0
 *   when a list is missing, the lists differ in length or no center is found,
 *   otherwise 1.
 * Evidence: func_11E250 extends the two corners by one point, and
 *   func_084680 writes the center of an object. The lists are the pointers at
 *   0x18 and 0x1C of the settings, each with points of 16 bytes at 0x04 and a
 *   count at 0x14. The function at LEVEL_02:0x1D2EC0 forwards to this function
 *   with the settings of the object. What the two lists describe is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x031AD8; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x031AD8 */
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
    char pad00[4];
    Vec4 *points;
    char pad08[0xC];
    unsigned short count;
} Path;

typedef struct {
    char pad00[0x18];
    Path *first;
    Path *second;
} Settings;

typedef struct {
    char pad00[0x30];
    Vec3 position;
} Actor;

extern float sqrtf(float x);
extern int func_084680(float *out, void *source);
extern void func_11E250(float *minimum, float *maximum, const float *point);

static inline void Sub(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static inline float Length(const Vec3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static inline void Copy(Vec3 *out, const Vec4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static inline void Lower(Vec3 *v, float d)
{
    v->x -= d;
    v->y -= d;
    v->z -= d;
}

static inline void Raise(Vec3 *v, float d)
{
    v->x += d;
    v->y += d;
    v->z += d;
}

int func_031AD8(Vec3 *low, Vec3 *high, Actor *actor, Settings *settings)
{
    Path *first = settings->first;
    Path *second = settings->second;
    Vec3 center;
    float radius;
    unsigned int i;

    if (first == 0 || second == 0)
        return 0;
    if (first->count != second->count)
        return 0;
    if (!func_084680(&center.x, actor))
        return 0;
    Sub(&center, &center, &actor->position);
    radius = Length(&center);
    {
        const Path *left = settings->first;
        const Path *right = settings->second;

        Copy(low, left->points);
        Copy(high, left->points);
        func_11E250(&low->x, &high->x, &right->points->x);
        for (i = 1; i < left->count; i++) {
            func_11E250(&low->x, &high->x, &left->points[i].x);
            func_11E250(&low->x, &high->x, &right->points[i].x);
        }
    }
    Lower(low, radius);
    Raise(high, radius);
    return 1;
}
