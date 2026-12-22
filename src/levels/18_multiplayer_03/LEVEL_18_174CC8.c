/* RAC5 role
 * Symbol: func_174CC8
 * Name: FireTurretShots
 * Kind: inferred
 * Subsystem: Objects / SentryTurretMP
 * Confidence: medium
 * Behavior: Aims a sentry turret and fires from two muzzle offsets. With a
 *   target the direction is the turret's forward axis scaled to the horizontal
 *   distance, with the height difference to the target, normalized; without
 *   one it is the forward axis itself. A matrix is built from the horizontal
 *   part of that direction and D_001CE2C8 as the up vector, its position is
 *   set to each offset transformed by the turret matrix, and func_1754C8 is
 *   called for both. The fired flag of the turret state is then set.
 * Evidence: The accepted turret update at 0x171300 calls it at its animation
 *   times. func_102DB8 is VEC_MulMat4Vec3 and func_1754C8 creates an object
 *   that probes the range ahead. The normalized direction only feeds the
 *   matrix through its x and z parts; the original name is not known.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x174CC8; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x174CC8 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 pos;
} Matrix;

typedef struct Obj Obj;

typedef struct {
    int f00;
    void *shot;
} Settings;

typedef struct {
    Obj *target;
    char pad04[0xC];
    unsigned char fired;
} State;

struct Obj {
    Matrix m;
    char pad40[0x14];
    Settings *settings;
    State *state;
};

extern const Vec4 D_001CE2C8;
extern const Vec3 D_001D8340;
extern const Vec3 D_001D8350;

extern float sqrtf(float x);
extern void func_102DB8(Vec4 *out, const Matrix *m, const Vec3 *v);
extern void *func_1754C8(Matrix *m, Obj *obj, void *shot);

static inline void Copy(Vec4 *d, const Vec4 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
    d->w = s->w;
}

static inline void Cross(Vec4 *d, const Vec4 *a, const Vec4 *b)
{
    d->x = a->y * b->z - a->z * b->y;
    d->y = a->z * b->x - a->x * b->z;
    d->z = a->x * b->y - a->y * b->x;
}

static inline void Normalize(Vec4 *v)
{
    float len;
    float inv;

    len = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len < 2.3841858e-7f)
        return;
    inv = 1.0f / sqrtf(len);
    v->x *= inv;
    v->y *= inv;
    v->z *= inv;
}

static inline void Orient(Matrix *m)
{
    Cross(&m->right, &D_001CE2C8, &m->forward);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, &m->forward, &m->right);
    m->up.w = 0.0f;
}

static inline void SetW(Matrix *m)
{
    m->right.w = 0.0f;
    m->up.w = 0.0f;
    m->forward.w = 0.0f;
    m->pos.w = 1.0f;
}

void func_174CC8(Obj *obj)
{
    State *state = obj->state;
    Settings *settings = obj->settings;
    Vec4 dir;
    Vec4 goal;
    Matrix m;
    float len;

    if (state->target) {
        Copy(&goal, &state->target->m.pos);
        dir.x = goal.x - obj->m.pos.x;
        dir.z = goal.z - obj->m.pos.z;
        len = sqrtf(dir.x * dir.x + dir.z * dir.z);
        dir.x = len * obj->m.forward.x;
        dir.y = goal.y - obj->m.pos.y;
        dir.z = len * obj->m.forward.z;
        Normalize(&dir);
    } else {
        Copy(&dir, &obj->m.forward);
    }
    m.forward.x = dir.x;
    m.forward.y = 0.0f;
    m.forward.z = dir.z;
    Orient(&m);
    SetW(&m);
    func_102DB8(&m.pos, &obj->m, &D_001D8340);
    func_1754C8(&m, obj, settings->shot);
    func_102DB8(&m.pos, &obj->m, &D_001D8350);
    func_1754C8(&m, obj, settings->shot);
    state->fired = 1;
}
