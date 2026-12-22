/* RAC5 role
 * Symbol: func_136F60
 * Name: ResetPathRider
 * Kind: descriptive
 * Subsystem: Actors / Path riders
 * Confidence: medium
 * Behavior: Resets an object that follows a path. It returns at once when
 *   the path or the state record is missing. Otherwise it restores the state
 *   vectors and constants, saves the position lowered by 100, and builds the
 *   forward axis from the horizontal direction of the first path segment, then
 *   the side and up axes. It scales the basis by 1.6, places the object on the
 *   first path point and starts mode b_105 through func_137530.
 * Evidence: The path points are four-word vectors read through the link at
 *   0x54, D_00175308 is used as the up direction in the cross product, and
 *   func_0FFDF0 scales the axes. The purpose of most reset fields is still
 *   unknown.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x136F60; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x136F60 */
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
    int w_00;
    Vec4 *points;
} Path;

typedef struct {
    Vec3 v_00;
    Vec3 v_0C;
    Vec3 v_18;
    int w_24;
    int w_28;
    int w_2C;
    int w_30;
    float f_34;
    int w_38;
    float f_3C;
    int w_40;
    int w_44;
    char pad_48[0x1C];
    int w_64;
    int w_68;
    int w_6C;
    int w_70;
    unsigned char b_74;
    unsigned char b_75;
    char pad_76[2];
    int w_78;
    char pad_7C[8];
    int w_84;
    int w_88;
    Vec3 v_8C;
    Vec3 v_98;
    float f_A4;
    int w_A8;
    int w_AC;
    int w_B0;
    float f_B4;
    int w_B8;
    char pad_BC[0xC];
    int w_C8;
    char pad_CC[0xC];
    int w_D8;
    Vec3 v_DC;
    char pad_E8[0x1C];
    unsigned char b_104;
    unsigned char b_105;
} RiderState;

typedef struct {
    Vec4 forward;
    Vec4 up;
    Vec4 side;
    Vec4 pos;
    char pad_40[0x14];
    Path **path;
    RiderState *state;
} Rider;

extern Vec3 D_001752D8;
extern Vec3 D_00175308;
extern float sqrtf(float x);
extern void func_0FFDF0(int flag, Rider *rider, float x, float y, float z);
extern void func_137530(Rider *rider, unsigned char mode, unsigned char force);

static __inline__ void CopyVec3(Vec3 *d, Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void Subtract(Vec3 *d, Vec3 *a, Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ void Cross(Vec3 *d, Vec3 *a, Vec3 *b)
{
    d->x = a->y * b->z - a->z * b->y;
    d->y = a->z * b->x - a->x * b->z;
    d->z = a->x * b->y - a->y * b->x;
}

static __inline__ float Length(Vec3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void ScaleTo(Vec3 *d, float scale, Vec3 *s)
{
    d->x = scale * s->x;
    d->y = scale * s->y;
    d->z = scale * s->z;
}

static __inline__ void Normalize(Vec3 *v)
{
    ScaleTo(v, 1.0f / Length(v), v);
}

void func_136F60(Rider *rider)
{
    Path **link;
    Path *path;
    RiderState *state;
    Vec4 step;

    link = rider->path;
    state = rider->state;
    if (link == 0)
        return;
    if (state == 0)
        return;
    CopyVec3(&state->v_00, &D_001752D8);
    CopyVec3(&state->v_18, &D_001752D8);
    CopyVec3(&state->v_0C, &D_001752D8);
    state->f_34 = 0.70000005f;
    state->f_3C = -1.0f;
    state->w_24 = 0;
    state->w_28 = 0;
    state->w_2C = 0;
    state->w_30 = 0;
    state->w_38 = 0;
    state->w_40 = 0;
    state->w_44 = 0;
    state->w_64 = 0;
    state->w_68 = 0;
    state->w_70 = 0;
    state->b_74 = 0;
    state->b_75 = 0;
    state->w_78 = 0;
    state->w_6C = -1;
    CopyVec3(&state->v_8C, &D_00175308);
    CopyVec3(&state->v_98, &D_001752D8);
    state->f_A4 = 10000.0f;
    state->f_B4 = 20.0f;
    state->w_A8 = 0;
    state->w_AC = 0;
    state->w_B0 = 0;
    state->w_B8 = 0;
    state->w_84 = 0;
    state->w_88 = 0;
    state->w_C8 = 0;
    state->w_D8 = 0;
    CopyVec3(&state->v_DC, (Vec3 *)&rider->pos);
    state->v_DC.y = state->v_DC.y - 100.0f;
    path = *link;
    Subtract((Vec3 *)&step, (Vec3 *)&path->points[1], (Vec3 *)&path->points[0]);
    step.y = 0.0f;
    step.w = 1.0f;
    ScaleTo((Vec3 *)&rider->forward, 1.0f / Length((Vec3 *)&step), (Vec3 *)&step);
    Cross((Vec3 *)&rider->side, (Vec3 *)&rider->forward, &D_00175308);
    Normalize((Vec3 *)&rider->side);
    Cross((Vec3 *)&rider->up, (Vec3 *)&rider->side, (Vec3 *)&rider->forward);
    func_0FFDF0(0, rider, 1.6f, 1.6f, 1.6f);
    CopyVec3((Vec3 *)&rider->pos, (Vec3 *)&path->points[0]);
    rider->pos.w = 1.0f;
    func_137530(rider, rider->state->b_105, 1);
    state->b_104 = 0;
}
