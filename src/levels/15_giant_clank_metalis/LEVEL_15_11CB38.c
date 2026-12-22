/* RAC5 role
 * Symbol: func_11CB38
 * Name: UpdateParticleGroups
 * Kind: descriptive
 * Subsystem: Effects / Particle emitter
 * Confidence: high
 * Behavior: Goes through every particle group of an emitter. A particle
 *   whose life counter is used up or which is older than 15 time units is
 *   released and replaced by the last one of its group. For every other
 *   particle it applies its rotation step, adds gravity to the velocity, moves
 *   the position by the velocity plus an extra gravity share, and when a trail
 *   is attached computes the new trail point from the emitter drift and
 *   extends the trail from the previous point. The particle count of each
 *   group is updated at the end.
 * Evidence: func_130100 gives the current time, func_0E9E40 multiplies two
 *   rotation matrices, func_0EABF0 transforms the drift point by the particle
 *   matrix, func_115BF8 updates the trail record and func_11CB10 releases it.
 *   That D_002F3DEC is the gravity vector is inferred from its use.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x11CB38, LEVEL_21.REL + 0x11CB38; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x11CB38 */
typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Mot {
    Vec3 pos;
    char pad_0C[0x24];
    Vec3 vel;
    float life;
    char pad_40[4];
    float time;
    int handle;
    int h4C;
    float scale;
    Vec3 vec54;
} Mot;

typedef struct Part {
    char pad_00[0x24];
    Mot m;
} Part;

typedef struct Group {
    struct Group *next_00;
    char pad_04[8];
    Part *base_0C;
    int count_10;
} Group;

typedef struct Cfg {
    char pad_00[0x1C];
    float step_1C;
    float step_20;
} Cfg;

typedef struct Obj {
    char pad_00[8];
    Group *list_08;
    char pad_0C[0xE4 - 0xC];
    Cfg *cfg_E4;
    char pad_E8[4];
    Vec3 drift_EC;
} Obj;

typedef struct Clock {
    char pad_00[0xC];
    int f_0C;
} Clock;

extern Clock D_002A8B5C;
extern Vec3 D_002F3DEC;

extern float func_130100(Clock *c, int *p);
extern void func_0E9E40(Part *p, float *q, Part *r);
extern void func_11CB10(Part *p);
extern void func_0EABF0(Vec3 *out, Part *p, Vec3 *in);
extern int func_115BF8(int h, Vec3 *v, Vec3 *out, Part *p, int old);

static __inline__ void Scale3(Vec3 *out, Vec3 *v, float k)
{
    out->x = k * v->x;
    out->y = k * v->y;
    out->z = k * v->z;
}

static __inline__ void Add3(Vec3 *out, Vec3 *v)
{
    out->x = out->x + v->x;
    out->y = out->y + v->y;
    out->z = out->z + v->z;
}

static __inline__ void AddScaled3(Vec3 *out, Vec3 *v, float k)
{
    out->x = out->x + v->x * k;
    out->y = out->y + v->y * k;
    out->z = out->z + v->z * k;
}

void func_11CB38(Obj *o)
{
    Group *g;
    Part *cur;
    Part *end;
    Mot *m;
    float now, dt, k;
    Vec3 step;
    Vec3 acc;
    Vec3 out;
    float life;

    now = func_130100(&D_002A8B5C, &D_002A8B5C.f_0C);
    dt = o->cfg_E4->step_1C;
    k = o->cfg_E4->step_20;
    for (g = o->list_08; g != 0; g = g->next_00) {
        cur = g->base_0C;
        end = cur + g->count_10;
        do {
            m = &cur->m;
            life = m->life;
            if (!(life < 0.0f)) {
                m->life = life - 1.0f;
                if (!(now - m->time > 15.0f)) {
                    func_0E9E40(cur, (float *)((char *)cur + 0x30), cur);
                    m->vel.x = m->vel.x + D_002F3DEC.x * dt;
                    m->vel.y = m->vel.y + D_002F3DEC.y * dt;
                    m->vel.z = m->vel.z + D_002F3DEC.z * dt;
                    Scale3(&step, &D_002F3DEC, k);
                    step.x = step.x + m->vel.x;
                    step.y = step.y + m->vel.y;
                    step.z = step.z + m->vel.z;
                    Add3(&m->pos, &step);
                    if (m->handle != -1) {
                        Scale3(&acc, &o->drift_EC, m->scale);
                        func_0EABF0(&out, cur, &acc);
                        m->h4C = func_115BF8(m->handle, &m->vec54, &out, cur, m->h4C);
                        m->vec54 = out;
                    }
                    cur++;
                    continue;
                }
            }
            func_11CB10(cur);
            end--;
            *cur = *end;
        } while (cur != end);
        g->count_10 = end - g->base_0C;
    }
}
