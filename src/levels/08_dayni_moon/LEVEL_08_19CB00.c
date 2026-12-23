/* RAC5 role
 * Symbol: func_19CB00
 * Name: UpdateTurretFire
 * Kind: descriptive
 * Subsystem: Enemies / Turret
 * Confidence: high
 * Behavior: Runs the four-state firing cycle stored at 0x93 of the state.
 *   State 0 starts an animation layer and sets an object flag when a target is
 *   found; state 1 waits until the layer time reaches 0.2, then creates a shot
 *   at the muzzle aimed at the target and shows an effect; state 2 waits for
 *   the end of the layer clip and starts a 1.5 second pause; state 3 counts
 *   the pause down and returns to state 0. Returns nothing. The second
 *   argument, the position of the player in the known call, is not read.
 * Evidence: func_19D868 reports the target position, func_093FA8,
 *   func_090B60 and func_093ED0 set up the layer, func_093F10 removes it, and
 *   func_0844E0 is called with the record found for key 0x769C0619 and the
 *   matrix built from muzzle and target. The enemy type is unknown.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x19CB00; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x19CB00 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 x;
    Vec4 y;
    Vec4 z;
    Vec4 w;
} Matrix;

typedef struct {
    char pad00[0x28];
    float duration;
} Clip;

typedef struct {
    int f00;
    Clip *clip;
    float time;
    char pad0C[8];
    char blend[4];
} Track;

typedef struct {
    char pad00[8];
    float rate;
    char pad0C[0xA0];
    char clips[4];
} Animator;

typedef struct {
    char pad00[0x2C];
    Vec3 muzzle;
    char pad38[0x44];
    char layer[8];
    Track *track;
    char pad88[4];
    float pause;
    char pad90[3];
    unsigned char state;
} State;

typedef struct Obj Obj;

typedef struct {
    char pad00[0x14];
    Obj *owner;
} Shot;

struct Obj {
    char pad00[0x48];
    Animator *animator;
    char pad4C[8];
    Shot *shot;
    State *state;
    char pad5C[8];
    unsigned int flags;
};

typedef struct {
    char pad00[0x24];
    unsigned int key;
    char pad28[0x44 - 0x28];
} Entry;

typedef struct {
    char pad00[0x34];
    Entry *entries;
    unsigned int count;
} Registry;

extern Vec4 D_00261B08;
extern Registry *D_0024FC50;

extern float sqrtf(float x);
extern int func_19D868(Obj *o, Vec3 *out);
extern void func_093FA8(void *layer, void *clip, float a, float b);
extern void func_090B60(void *blend, int slot, float weight);
extern int func_093ED0(Animator *animator, void *layer);
extern int func_093F10(Animator *animator, void *layer);
extern Obj *func_0844E0(Entry *entry, unsigned int key, Matrix *m, int flags);
extern void func_0E70F0(float f0, float f1, float f2, int kind, Vec3 *pos, unsigned int color, int alpha, int count, int extra, unsigned int tint);

static inline void Sub(Vec4 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static inline void Cross(Vec4 *o, const Vec4 *a, const Vec4 *b)
{
    o->x = a->y * b->z - a->z * b->y;
    o->y = a->z * b->x - a->x * b->z;
    o->z = a->x * b->y - a->y * b->x;
}

static inline void Copy(Vec4 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static inline void Normalize(Vec4 *v)
{
    float len = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(len < 2.384185791015625e-07f)) {
        float inv = 1.0f / sqrtf(len);

        v->x *= inv;
        v->y *= inv;
        v->z *= inv;
    }
}

static inline void CompleteBasis(Matrix *m, const Vec4 *up)
{
    Cross(&m->x, up, &m->z);
    m->x.w = 0.0f;
    Normalize(&m->x);
    Cross(&m->y, &m->z, &m->x);
    m->y.w = 0.0f;
}

static inline void SetLastColumn(Matrix *m)
{
    m->x.w = 0.0f;
    m->y.w = 0.0f;
    m->z.w = 0.0f;
    m->w.w = 1.0f;
}

static inline Entry *FindEntry(unsigned int key)
{
    unsigned int i;

    for (i = 0; i < D_0024FC50->count; i++) {
        if (D_0024FC50->entries[i].key == key)
            return &D_0024FC50->entries[i];
    }
    return 0;
}

static inline Obj *Create(unsigned int class_key, unsigned int key, Matrix *m)
{
    Entry *entry = FindEntry(class_key);

    if (entry == 0)
        return 0;
    return func_0844E0(entry, key, m, 0xFF);
}

void func_19CB00(Obj *o, void *point)
{
    State *state = o->state;

    switch (state->state) {
    case 0:
        if (func_19D868(o, 0)) {
            func_093FA8(state->layer, o->animator->clips, 0.0f, 0.0f);
            func_090B60(state->track->blend, 0, 0.0f);
            func_093ED0(o->animator, state->layer);
            o->flags |= 0x40000;
            state->state = 1;
        }
        break;
    case 1:
        if (state->track->time >= 0.2f) {
            Vec3 target;
            Matrix m;
            Obj *shot;

            func_19D868(o, &target);
            Sub(&m.z, &target, &state->muzzle);
            SetLastColumn(&m);
            Normalize(&m.z);
            CompleteBasis(&m, &D_00261B08);
            Copy(&m.w, &state->muzzle);
            shot = Create(0x769C0619, 0x1E11EBD7, &m);
            if (shot != 0) {
                shot->shot->owner = o;
                func_0E70F0(2.5f, 0.0f, 0.20000001788139343f, 2, &state->muzzle, 0xFF4080FF, 0xFF, 10, 0, 0xFFFFFFFF);
                o->flags &= ~0x40000;
                state->state = 2;
            }
        }
        break;
    case 2:
        if (state->track->time + o->animator->rate * 0.03333333507180214f > state->track->clip->duration) {
            func_093F10(o->animator, state->layer);
            state->pause = 1.5f;
            state->state = 3;
        }
        break;
    case 3:
        state->pause -= 0.03333333507180214f;
        if (state->pause < 0.0f)
            state->state = 0;
        break;
    }
}
