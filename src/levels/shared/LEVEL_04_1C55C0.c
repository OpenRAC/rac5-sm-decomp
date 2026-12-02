/* USA LEVEL_04 0x1C55C0, 312 bytes. The GNU EE trial route reproduces
 * the Metalis, Dayni Moon and Treehouse placements with reviewed local bindings.
 * The default link first differs at +0x50 in Dayni Moon and Treehouse.
 * Reopen when the placement rows and typed producer declarations are integrated. */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad_00[0x30];
    Vec3 position;
} Obj;

typedef struct {
    Obj *owner;
    unsigned int visible_time;
    unsigned int life;
} Context;

typedef struct Particle {
    void (*update)(struct Particle *);
    char pad_04;
    unsigned char visible;
    char pad_06[2];
    int effect_id;
    Vec3 origin;
    char pad_18[8];
    Vec3 endpoint;
    char pad_2C[4];
    Context context;
} Particle;

extern void *D_0020F858;
extern Vec3 D_00231808;
extern void func_09A948(int *address);
extern void func_08FE08(void *position, int effect_id, float scale);

static __inline__ void VecScale(Vec3 *out, const Vec3 *v, float scale)
{
    out->x = v->x * scale;
    out->y = v->y * scale;
    out->z = v->z * scale;
}

static __inline__ void VecCopy(Vec3 *out, const Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void VecAdd(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

void func_1C55C0(Particle *particle)
{
    Context *context = &particle->context;
    Vec3 offset;

    if (--context->visible_time == 0) {
        particle->visible = 0;
    }
    if (--context->life == 0 && particle->visible == 0) {
        if (particle != 0) {
            if (particle == D_0020F858) {
                D_0020F858 = 0;
            } else {
                func_09A948((int *)particle);
            }
        }
    } else {
        func_08FE08(&context->owner->position, particle->effect_id, 1.5f);
        VecScale(&offset, &D_00231808, 1.5f);
        VecCopy(&particle->origin, &context->owner->position);
        VecAdd(&particle->endpoint, &context->owner->position, &offset);
    }
}
