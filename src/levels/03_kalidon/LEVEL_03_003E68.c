/* RAC5 role
 * Symbol: func_003E68
 * Name: StepInterpolatedPosition
 * Kind: descriptive
 * Subsystem: Hero / Grind and rail motion
 * Confidence: medium
 * Behavior: Saves the current position of the state behind D_002078D4,
 *   advances its time by the stored step and sets the position to the linear
 *   blend of two points, or to the end point once the time reaches 1. It then
 *   stores the displacement of this frame, the difference from a stored base
 *   displacement, that difference projected on the plane of a stored normal,
 *   and the length of the projection. When the vertical base displacement is
 *   not zero it is passed to func_007BB8.
 * Evidence: func_007BB8 adds its argument to one float in each entry of a
 *   128-entry ring in the same state, which shifts recorded heights. The
 *   subsystem that owns the state is not established beyond these fields, so
 *   the subsystem label is tentative.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x003E68; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x003E68 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_000[0x60];
    Vec3 normal;
    char pad_06C[0x100];
    Vec3 pos;
    Vec3 from;
    Vec3 to;
    float time;
    float time_step;
    Vec3 old_pos;
    Vec3 base_move;
    Vec3 move;
    Vec3 move_change;
    Vec3 planar_change;
    float planar_length;
} State;

extern State *D_002078D4[1];
extern float sqrtf(float x);
extern void func_007BB8(float offset);

static __inline__ void Sub3(Vec3 *dst, Vec3 *a, Vec3 *b)
{
    dst->x = a->x - b->x;
    dst->y = a->y - b->y;
    dst->z = a->z - b->z;
}

static __inline__ void Lerp3(Vec3 *dst, Vec3 *a, Vec3 *b, float time)
{
    float rest = 1.0f - time;

    dst->x = a->x * rest + b->x * time;
    dst->y = a->y * rest + b->y * time;
    dst->z = a->z * rest + b->z * time;
}

static __inline__ void ProjectOnPlane(Vec3 *dst, Vec3 *v, Vec3 *normal)
{
    float dot = v->x * normal->x + v->y * normal->y + v->z * normal->z;

    dst->x = v->x - normal->x * dot;
    dst->y = v->y - normal->y * dot;
    dst->z = v->z - normal->z * dot;
}

static __inline__ float Length3(Vec3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

void func_003E68(void)
{
    Vec3 previous;

    D_002078D4[0]->old_pos = D_002078D4[0]->pos;
    previous = D_002078D4[0]->pos;
    D_002078D4[0]->time += D_002078D4[0]->time_step;
    if (D_002078D4[0]->time >= 1.0f) {
        D_002078D4[0]->time = 1.0f;
        D_002078D4[0]->pos = D_002078D4[0]->to;
    } else {
        Lerp3(&D_002078D4[0]->pos, &D_002078D4[0]->from, &D_002078D4[0]->to, D_002078D4[0]->time);
    }
    Sub3(&D_002078D4[0]->move, &D_002078D4[0]->pos, &previous);
    Sub3(&D_002078D4[0]->move_change, &D_002078D4[0]->move, &D_002078D4[0]->base_move);
    ProjectOnPlane(&D_002078D4[0]->planar_change, &D_002078D4[0]->move_change, &D_002078D4[0]->normal);
    D_002078D4[0]->planar_length = Length3(&D_002078D4[0]->planar_change);
    if (D_002078D4[0]->base_move.y != 0.0f) {
        func_007BB8(D_002078D4[0]->base_move.y);
    }
}
