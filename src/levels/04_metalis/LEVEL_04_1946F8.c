/* RAC5 role
 * Symbol: func_1946F8
 * Name: UpdateTurningPlatformWithRider
 * Kind: inferred
 * Subsystem: Moby / Turning platform
 * Confidence: medium
 * Behavior: Steps an object that turns along a timed angle curve in one of
 *   two directions; when the curve ends it calls a finish helper for the
 *   linked record and changes to state 4 or 5. When the global player block
 *   points to this object and the player speed is at most 0.1, it stores the
 *   player position in the object space before the turn and afterwards moves
 *   the player offset by the displacement. When the player no longer rides it,
 *   the last displacement fades out over fifteen steps.
 * Evidence: func_194608 advances the timer and returns the angle,
 *   func_194450 rotates the object, func_132B08 and func_1322E0 build and
 *   apply the matrices, and func_130B60 receives the player block with the
 *   inverse matrix. D_0024F950 +0x334 is compared with the object, which
 *   suggests the object under the player; its exact meaning is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x1946F8; one complete USA placement
 */

/* LEVEL_04.REL:0x1946F8 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad_00[0x30];
    Vec3 pos_30;
    char pad_3C[0x2F8];
    void *held_334;
    char pad_338[8];
    float speed_340;
    char pad_344[0x760];
    Vec3 off_AA4;
    char pad_AB0[4];
    char blk_AB4[1];
} Game;

typedef struct {
    char pad_00[0x18];
    float f_18;
    int id_1C;
    Vec3 off_20;
} Node;

typedef struct {
    float m[16];
    char pad_40[5];
    unsigned char state_45;
    char pad_46[0x12];
    Node *node_58;
} Obj;

extern Game D_0024F950;
extern float fabsf(float x);
extern void func_132B08(float *m, Obj *o, int a2);
extern void func_1322E0(float *out, float *m, float *v);
extern int func_194608(Obj *o, float *out);
extern void func_083F98(int a);
extern void func_194378(Obj *o, int a1);
extern void func_194450(Obj *o, float angle);
extern void func_130B60(char *blk, float *m, Obj *o);

static __inline__ int Still(Game *g)
{
    return fabsf(g->speed_340) <= 0.10000000149011612f;
}

static __inline__ void Sub(Vec3 *o, Vec4 *a, Vec3 *b)
{
    o->x = a->x - b->x;
    o->y = a->y - b->y;
    o->z = a->z - b->z;
}

static __inline__ void Add(Vec3 *o, Vec3 *b)
{
    o->x = o->x + b->x;
    o->y = o->y + b->y;
    o->z = o->z + b->z;
}

static __inline__ void AddScaled(Vec3 *o, Vec3 *b, float k)
{
    o->x = o->x + b->x * k;
    o->y = o->y + b->y * k;
    o->z = o->z + b->z * k;
}

static __inline__ void GetInverse(float *m, Obj *o)
{
    func_132B08(m, o, 0);
    m[3] = 0.0f;
    m[7] = 0.0f;
    m[11] = 0.0f;
    m[15] = 1.0f;
}

void func_1946F8(Obj *o)
{
    Game *g = &D_0024F950;
    Node *n = o->node_58;
    int active = 0;
    Vec4 v;
    float m[16];

    if (g->held_334 == o)
        active = Still(g);
    if (active) {
        GetInverse(m, o);
        func_1322E0(&v.x, m, &g->pos_30.x);
    }
    if (o->state_45 == 2) {
        float angle;

        if (func_194608(o, &angle)) {
            func_083F98(n->id_1C);
            func_194378(o, 4);
        } else {
            func_194450(o, 3.7380940914154053f - angle);
        }
    } else {
        float angle;

        if (func_194608(o, &angle)) {
            func_083F98(n->id_1C);
            func_194378(o, 5);
        } else {
            func_194450(o, angle + 2.390263319015503f);
        }
    }
    if (active) {
        Vec4 out;

        func_1322E0(&out.x, o->m, &v.x);
        Sub(&n->off_20, &out, &g->pos_30);
        Add(&g->off_AA4, &n->off_20);
        func_130B60(g->blk_AB4, m, o);
        n->f_18 = 1.0f;
    } else if (n->f_18 > 0.0f) {
        AddScaled(&g->off_AA4, &n->off_20, n->f_18);
        n->f_18 = n->f_18 - 0.06666667014360428f;
    }
}
