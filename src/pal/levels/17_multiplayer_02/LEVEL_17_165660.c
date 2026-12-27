/* RAC5 role
 * Symbol: func_165660
 * Name: RazorbackSpike_Activate
 * Kind: descriptive
 * Subsystem: Enemies / Razorback
 * Confidence: medium
 * Behavior: Exchanges the forward and up axes of the spike through a local
 *   copy and reverses its side axis. The motion step becomes the new forward
 *   axis scaled by about 0.6 times the value of func_024240. A ray starting 0.1 units ahead
 *   with the stored reach is tested: on a hit the reach is multiplied by the
 *   returned fraction and the hit byte is set, otherwise the byte is cleared.
 *   The motion is marked active, the attachment record is filled with the
 *   owner and mode 2, and the function returns 1.
 * Evidence: The body is the activate slot of RazorbackSpike, and func_024240
 *   returns 0.7 to 1.0 depending on a small selector. func_0F1AF0 is a ray
 *   query that returns -1 when nothing is hit; its definition is not yet
 *   recovered.
 * Scope: SCES_550.19, LEVEL_17.REL + 0x166A28
 */

/* LEVEL_17.REL:0x166A28 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 v;
    float w;
} Vec4;

typedef struct {
    Vec3 step;
    float pad_0C;
    float reach;
    char pad_14[0x08];
    unsigned char active;
} Motion;

typedef struct {
    int unk_00;
    char pad_04[0x0A];
    unsigned char mode;
    char pad_0F;
    void *owner;
    int unk_14;
} Attachment;

typedef struct {
    Vec3 side;
    float pad_0C;
    Vec4 forward;
    Vec4 up;
    Vec3 pos;
    char pad_3C[0x0A];
    unsigned char hit;
    char pad_47[0x0D];
    Motion *motion;
    Attachment *attachment;
} Obj;

typedef struct {
    Vec3 start;
    Vec3 end;
    Vec3 delta;
    int pad_24[3];
} Ray;

extern float func_024240(void);
extern int func_0F1AF0(Ray *ray, float *fraction);

static __inline__ void Copy4(Vec4 *dst, Vec4 *src)
{
    dst->v.x = src->v.x;
    dst->v.y = src->v.y;
    dst->v.z = src->v.z;
    dst->w = src->w;
}

static __inline__ void Negate3(Vec3 *v)
{
    v->x = -v->x;
    v->y = -v->y;
    v->z = -v->z;
}

static __inline__ void Scale3(Vec3 *dst, Vec3 *src, float scale)
{
    dst->x = scale * src->x;
    dst->y = scale * src->y;
    dst->z = scale * src->z;
}

static __inline__ void Add3(Vec3 *dst, Vec3 *a, Vec3 *b)
{
    dst->x = a->x + b->x;
    dst->y = a->y + b->y;
    dst->z = a->z + b->z;
}

static __inline__ void AddScaled3(Vec3 *dst, Vec3 *base, Vec3 *dir, float scale)
{
    dst->x = base->x + dir->x * scale;
    dst->y = base->y + dir->y * scale;
    dst->z = base->z + dir->z * scale;
}

static __inline__ void SetRayLength(Ray *ray, Vec3 *dir, float length)
{
    Scale3(&ray->delta, dir, length);
    Add3(&ray->end, &ray->start, &ray->delta);
}

int func_165660(Obj *obj)
{
    Motion *motion = obj->motion;
    Attachment *attachment = obj->attachment;
    Vec4 saved;
    Ray ray;
    float fraction;

    Copy4(&saved, &obj->forward);
    Copy4(&obj->forward, &obj->up);
    Copy4(&obj->up, &saved);
    Negate3(&obj->side);
    Scale3(&motion->step, &obj->forward.v, func_024240() * (0.5f * STEP));
    AddScaled3(&ray.start, &obj->pos, &obj->forward.v, 0.1f);
    SetRayLength(&ray, &obj->forward.v, motion->reach);
    if (func_0F1AF0(&ray, &fraction) != -1) {
        motion->reach = motion->reach * fraction;
        obj->hit = 1;
    } else {
        obj->hit = 0;
    }
    motion->active = 1;
    attachment->unk_14 = 0;
    attachment->owner = obj;
    attachment->mode = 2;
    attachment->unk_00 = 0;
    return 1;
}
