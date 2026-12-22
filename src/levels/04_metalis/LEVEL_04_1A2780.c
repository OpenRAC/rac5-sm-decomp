/* RAC5 role
 * Symbol: func_1A2780
 * Name: SpawnOrientedEffect
 * Kind: descriptive
 * Subsystem: Effects / Spawn
 * Confidence: medium
 * Behavior: Builds a matrix whose rows come from cross products of the given
 *   direction with two fixed axes and whose last row is the given position,
 *   looks up one fixed key in the table at D_002201B0 and creates the object
 *   from the entry found. On success it sets flag 0x40 on the material of its
 *   current mesh, gives it two random bytes and a scale of 0.1, and, when a
 *   frame with three unit axes and the needed host flag is passed, links the
 *   object to that frame and stores the matrix relative to it. Returns the
 *   object, or 0 when the key is missing.
 * Evidence: func_07F9D0 receives the table entry, the key, the matrix and
 *   the value 255 and returns the object, as in its other callers. func_132B08
 *   and func_134390 produce the stored relative matrix from the frame. What
 *   the created object shows is not known.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x1A2780; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x1A2780 */
typedef struct Vec4 { float x, y, z, w; } Vec4;
typedef struct Ent {
    unsigned char pad00[0x24];
    unsigned int key;
    unsigned char pad28[0x44 - 0x28];
} Ent;
typedef struct Tbl {
    unsigned char pad00[0x34];
    Ent *items;
    unsigned int count;
} Tbl;
typedef struct Flags {
    unsigned char pad00[0x68];
    unsigned int f68;
} Flags;
typedef struct Mid {
    unsigned char pad00[0xC];
    Flags *p0C;
} Mid;
typedef struct Info {
    unsigned char pad00[4];
    Mid *p04;
    unsigned char pad08[0x34 - 8];
} Info;
typedef struct Mesh {
    unsigned char pad00[4];
    Info *list;
} Mesh;
typedef struct Aux {
    float f00;
    Vec4 *p04;
    unsigned char m08[0x30];
    unsigned char m38[0x40];
} Aux;
typedef struct Obj {
    float f00;
    unsigned char pad04[0x14 - 4];
    float f14;
    unsigned char pad18[0x28 - 0x18];
    float f28;
    unsigned char pad2C[0x40 - 0x2C];
    Mesh *mesh;
    unsigned char idx;
    unsigned char pad45[0x58 - 0x45];
    Aux *aux;
    unsigned char pad5C[0x78 - 0x5C];
    unsigned char r78;
    unsigned char r79;
} Obj;
typedef struct Host {
    unsigned char pad00[0x10];
    struct { unsigned char pad[0x3C]; unsigned int flags; } *p10;
} Host;
typedef struct Frame {
    float v0[4];
    float v1[4];
    float v2[4];
    unsigned char pad[0x10];
    Host *host;
} Frame;

extern Tbl *D_002201B0;
extern float D_00231828[3];
extern float D_00231808[3];
extern float sqrtf(float);
extern float fabsf(float);
extern int rand(void);
extern Obj *func_07F9D0(Ent *e, unsigned int key, Vec4 *m, int n);
extern void func_12FA10(void *d, void *s);
extern void func_132B08(void *d, void *s, int n);
extern void func_134390(void *d, void *a, void *b);

static inline int IsUnit(float *v)
{
    return fabsf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2] - 1.0f) <= 9.999999747378752e-06f;
}

static inline Ent *FindEnt(Tbl *t, unsigned int key)
{
    unsigned int i;

    for (i = 0; i < t->count; i++) {
        if (t->items[i].key == key) {
            return &t->items[i];
        }
    }
    return 0;
}

Obj *func_1A2780(float *a0, float *a1, Frame *a2)
{
    Vec4 c;
    Vec4 m[4];
    Obj *o;
    Aux *x;
    Ent *r;
    float len2;
    float inv;
    unsigned char tmp[0x40];

    c.x = D_00231828[1] * a1[2] - D_00231828[2] * a1[1];
    c.y = D_00231828[2] * a1[0] - D_00231828[0] * a1[2];
    c.z = D_00231828[0] * a1[1] - D_00231828[1] * a1[0];
    c.w = 0;
    m[2].x = c.x;
    m[2].y = c.y;
    m[2].z = c.z;
    m[2].w = c.w;
    m[0].x = D_00231808[1] * c.z - D_00231808[2] * c.y;
    m[0].y = D_00231808[2] * c.x - D_00231808[0] * c.z;
    m[0].z = D_00231808[0] * c.y - D_00231808[1] * c.x;
    m[0].w = c.w;
    len2 = m[0].x * m[0].x + m[0].y * m[0].y + m[0].z * m[0].z;
    if (!(len2 < 2.384185791015625e-07f)) {
        inv = 1.0f / sqrtf(len2);
        m[0].x *= inv;
        m[0].y *= inv;
        m[0].z *= inv;
    }
    m[1].x = m[2].y * m[0].z - m[2].z * m[0].y;
    m[1].y = m[2].z * m[0].x - m[2].x * m[0].z;
    m[1].z = m[2].x * m[0].y - m[2].y * m[0].x;
    m[3].x = a0[0];
    m[3].y = a0[1];
    m[3].z = a0[2];
    m[3].w = 1.0f;
    m[0].w = 0;
    m[1].w = 0;
    m[2].w = 0;
    r = FindEnt(D_002201B0, 0x3448A16B);
    if (r == 0) {
        o = 0;
    } else {
        o = func_07F9D0(r, 0x3448A16B, m, 0xFF);
    }
    if (o) {
        x = o->aux;
        o->mesh->list[o->idx].p04->p0C->f68 |= 0x40;
        o->r78 = rand() % 0xFF;
        o->r79 = rand() % 0xFF;
        x->f00 = 0.1f;
        o->f00 = 0.1f;
        o->f14 = x->f00;
        o->f28 = x->f00;
        if (a2 && (a2->host->p10->flags & 8) && (unsigned char)IsUnit(a2->v0) && (unsigned char)IsUnit(a2->v1) && (unsigned char)IsUnit(a2->v2)) {
            x->p04 = (Vec4 *)a2;
            func_12FA10(x->m08, a2);
            func_132B08(tmp, x->p04, 0);
            func_134390(x->m38, o, tmp);
        } else {
            x->p04 = 0;
        }
    }
    return o;
}
