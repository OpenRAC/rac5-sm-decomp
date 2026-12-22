/* RAC5 role
 * Symbol: func_0165F8
 * Name: PickPointOnViewPlane
 * Kind: descriptive
 * Subsystem: Camera / Placement
 * Confidence: medium
 * Behavior: Measures how far the target lies along the horizontal view
 *   direction, clamps that depth between the two limits, and adds the camera
 *   value from func_0037C8. It derives a sideways shift from func_001310 and
 *   the distance, gives it the sign of the target's side of the view, and
 *   scales it by 0.95. The resulting horizontal point, built from the camera
 *   position, right axis and view direction, is written to the output.
 * Evidence: func_003200 returns the current camera object, whose axes and
 *   position are read at offsets 0, 0x20 and 0x30. The meaning of the two
 *   camera values added to the distance and shift is still unknown.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x0165F8; one complete USA placement
 */

/* LEVEL_10.REL:0x0165F8 */
typedef struct {
    float x, y, z;
} V3;

typedef struct {
    float x, z;
} V2;

typedef struct {
    V3 right;
    float w0C;
    V3 up;
    float w1C;
    V3 forward;
    float w2C;
    V3 pos;
} Frame;

extern float sqrtf(float x);
extern unsigned int func_003200(void);
extern float func_0037C8(void);
extern float func_001310(void);

static __inline__ float NormalizeXZ(V2 *out, V3 *v)
{
    float scale = v->x * v->x + v->z * v->z;
    float length;

    if (scale < 2.384185791015625e-07f)
        return 0.0f;
    length = sqrtf(scale);
    scale = 1.0f / length;
    out->x = scale * v->x;
    out->z = scale * v->z;
    return length;
}

static __inline__ void SubV3(V3 *out, V3 *a, V3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float *Clamp(float *value, float *low, float *high)
{
    if (*value < *low)
        return low;
    if (*high < *value)
        return high;
    return value;
}

static __inline__ void AddSide(V2 *out, V3 *base, V3 *dir, float amount)
{
    out->x = base->x + dir->x * amount;
    out->z = base->z + dir->z * amount;
}

static __inline__ void AddForward(V2 *out, V2 *dir, float amount)
{
    out->x += dir->x * amount;
    out->z += dir->z * amount;
}

void func_0165F8(float low, float high, V2 *out, V3 *target)
{
    Frame *view;
    V3 offset;
    V2 forward;
    float length;
    float depth;
    float distance;
    float shift;

    view = (Frame *)func_003200();
    length = NormalizeXZ(&forward, &view->forward);
    SubV3(&offset, target, &view->pos);
    depth = offset.x * view->forward.x + offset.z * view->forward.z;
    distance = *Clamp(&depth, &low, &high) + func_0037C8();
    shift = func_001310() * (distance / length);
    if (offset.x * view->right.x + offset.y * view->right.y + offset.z * view->right.z < 0.0f)
        shift = -shift;
    AddSide(out, &view->pos, &view->right, shift * 0.95f);
    AddForward(out, &forward, distance);
}
