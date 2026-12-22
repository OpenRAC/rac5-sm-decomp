/* RAC5 role
 * Symbol: func_033B20
 * Name: PlaceAttachedPartPair
 * Kind: descriptive
 * Subsystem: Level objects / Attachments
 * Confidence: medium
 * Behavior: Takes the direction from the object to its anchor and builds a
 *   unit vector perpendicular to it and to a global axis. Each of the group's
 *   two parts, when present, is placed at the anchor position offset along
 *   that vector by its own table distance and raised by a height from the
 *   anchor's data. Each part then gets its position through func_162EE8 and a
 *   follow-up call to func_163018.
 * Evidence: func_162EE8 copies the vector into the part, and the two
 *   distances come from D_00227498. The role of func_163018 and which object
 *   uses this routine are still unknown.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x033B20; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x033B20 */
typedef struct {
    char pad0[0x10];
    float height;
} Top;

typedef struct {
    Top *top;
} Link;

typedef struct {
    char pad0[0x30];
    float pos[3];
    char pad1[0x1C];
    Link *link;
} Anchor;

typedef struct {
    char pad0[0x45];
    unsigned char kind;
} Part;

typedef struct {
    Anchor *anchor;
    Part *part[2];
} Group;

typedef struct {
    char pad0[0x30];
    float pos[3];
    char pad1[0x1C];
    Group *group;
} Obj;

typedef struct {
    float x, y, z;
} Vec3;

extern float D_00231808[3];
extern float D_00227498[2];
extern float sqrtf(float x);
extern void func_162EE8(Part *p, float *pos);
extern void func_163018(Part *p, int kind, int n);

static __inline__ void Copy3(float *o, float *a)
{
    o[0] = a[0];
    o[1] = a[1];
    o[2] = a[2];
}

static __inline__ void Sub3(float *o, float *a, float *b)
{
    o[0] = a[0] - b[0];
    o[1] = a[1] - b[1];
    o[2] = a[2] - b[2];
}

static __inline__ void Cross3(float *o, float *a, float *b)
{
    o[0] = a[1] * b[2] - a[2] * b[1];
    o[1] = a[2] * b[0] - a[0] * b[2];
    o[2] = a[0] * b[1] - a[1] * b[0];
}

static __inline__ void Normalize3(float *v)
{
    float len2 = v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
    float inv;

    if (len2 < 2.384185791015625e-07f)
        return;
    inv = 1.0f / sqrtf(len2);
    v[0] = v[0] * inv;
    v[1] = v[1] * inv;
    v[2] = v[2] * inv;
}

static __inline__ void MulAdd3(float *o, float *a, float *b, float k)
{
    o[0] = a[0] + b[0] * k;
    o[1] = a[1] + b[1] * k;
    o[2] = a[2] + b[2] * k;
}

void func_033B20(Obj *obj)
{
    Group *g = obj->group;
    float d[3];
    float c[3];
    float o[3];
    float t[3];
    unsigned int i;

    Copy3(t, g->anchor->pos);
    Sub3(d, t, obj->pos);
    Cross3(c, D_00231808, d);
    Normalize3(c);
    for (i = 0; i < 2; i++) {
        if (g->part[i] != 0) {
            MulAdd3(o, t, c, D_00227498[i]);
            o[1] += g->anchor->link->top->height;
            func_162EE8(g->part[i], o);
            func_163018(g->part[i], g->part[i]->kind, 2);
        }
    }
}
