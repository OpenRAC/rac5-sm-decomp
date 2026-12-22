/* RAC5 role
 * Symbol: func_185748
 * Name: BounceOffSurface
 * Kind: descriptive
 * Subsystem: Physics / Debris motion
 * Confidence: high
 * Behavior: Reflects a velocity off a surface normal, scales it by the
 *   restitution and deflects it sideways by a random part of its speed; the
 *   tumble axis becomes the unit cross product of normal and velocity and the
 *   spin rate is rescaled at random. Plays the bounce sound when one is given
 *   and adds a normal push scaled by the friction. Returns 1 when the object
 *   should come to rest (floor contact at low speed), otherwise 0, and does
 *   nothing when the velocity already points away from the surface.
 * Evidence: The caller at 0x1D0770 passes the normal of the hit triangle at
 *   offset 8 of a 76-byte record and treats a nonzero result as a stop. The
 *   sound goes through SND_PlayPositionalSound with the object's position; the
 *   parameters at offsets 0xC and 0x10 are named friction and restitution from
 *   how they scale the vectors.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x185748; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x185748 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    char pad_00[0x30];
    Vec3 pos_30;
} Obj;

typedef struct {
    Vec3 vel_00;
    float f_0C;
    Vec3 axis_10;
    float spin_1C;
} Motion;

typedef struct {
    char pad_00[0xC];
    float friction_0C;
    float restitution_10;
    void *sound_14;
} Params;

extern unsigned int D_001A2C64;
extern int SND_PlayPositionalSound(void *snd, Vec3 *pos, float f12, void *out, unsigned int id)
    __asm__("SND_PlayPositionalSound__FP9GDE_SoundPC4VEC3fPP14SND_PositionalUi");
extern int rand(void);
extern float sqrtf(float x);
extern float fabsf(float x);

static __inline__ void Scale(Vec3 *v, float k)
{
    v->x = v->x * k;
    v->y = v->y * k;
    v->z = v->z * k;
}

static __inline__ void AddScaled(Vec3 *v, Vec3 *a, float k)
{
    v->x = v->x + a->x * k;
    v->y = v->y + a->y * k;
    v->z = v->z + a->z * k;
}

static __inline__ void Copy(Vec3 *d, Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ float RandomRange(float lo, float hi)
{
    float span = hi - lo;

    return (float)rand() * 4.656613e-10f * span + lo;
}

int func_185748(Obj *o, Motion *m, Params *p, void *b, void *a, Vec3 *n)
{
    Vec3 c;
    float d;
    float speed;
    float len2;
    float t;
    float k;

    d = -(n->x * m->vel_00.x + n->y * m->vel_00.y + n->z * m->vel_00.z);
    if (d < 0.0f) {
        return 0;
    }
    if (p->sound_14 != 0) {
        SND_PlayPositionalSound(p->sound_14, &o->pos_30, 0.0f, 0, D_001A2C64);
    }
    if (n->y >= 0.7f && m->vel_00.y < 0.0f && m->vel_00.y >= -0.040000003f) {
        if (m->vel_00.x * m->vel_00.x + m->vel_00.z * m->vel_00.z < 1.0f) {
            return 1;
        }
    }
    AddScaled(&m->vel_00, n, d);
    Scale(&m->vel_00, p->restitution_10);
    c.x = n->y * m->vel_00.z - n->z * m->vel_00.y;
    c.y = n->z * m->vel_00.x - n->x * m->vel_00.z;
    c.z = n->x * m->vel_00.y - n->y * m->vel_00.x;
    speed = sqrtf(m->vel_00.x * m->vel_00.x + m->vel_00.y * m->vel_00.y + m->vel_00.z * m->vel_00.z);
    len2 = c.x * c.x + c.y * c.y + c.z * c.z;
    if (len2 > 9.9999994e-11f) {
        Scale(&c, 1.0f / sqrtf(len2));
        t = RandomRange(-0.8f, 0.8f);
        k = speed * t;
        t = 1.0f - fabsf(t);
        m->vel_00.x = m->vel_00.x * t + c.x * k;
        m->vel_00.y = m->vel_00.y * t + c.y * k;
        m->vel_00.z = m->vel_00.z * t + c.z * k;
        if (speed <= 0.01f || 0.62831855f <= fabsf(m->spin_1C)) {
            m->spin_1C = m->spin_1C * 0.3f;
        } else {
            m->spin_1C = m->spin_1C * RandomRange(0.3f, 1.7f);
        }
        if ((float)rand() * 4.656613e-10f < 0.3f) {
            m->spin_1C = -m->spin_1C;
        }
        Copy(&m->axis_10, &c);
    } else {
        m->spin_1C = 0.0f;
    }
    AddScaled(&m->vel_00, n, d * p->friction_0C);
    return 0;
}
