/* RAC5 role
 * Symbol: func_194860
 * Name: SpawnThrownPieceNear
 * Kind: descriptive
 * Subsystem: Effects / Thrown pieces
 * Confidence: high
 * Behavior: Spawns one thrown piece near a point. Its matrix is the default
 *   one scaled by a random factor from 0.1 to 0.75 and placed at a random spot
 *   on a horizontal circle of radius 4 around the point. The throw direction
 *   is the reference axis D_00230D88 plus a random horizontal part of length
 *   0.4. When the model entry and the object are available, one word of its
 *   work record is cleared and the throw is started; nothing is returned.
 * Evidence: func_07C350 creates an object from the table entry 0x77643104
 *   and func_1E03B8 starts the throw with the constant table D_0023DE60, the
 *   direction and -1. Random numbers are rand scaled by 2 to the power -31.
 *   The cleared word at 0x3C of the work record has no known name.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x194860; one complete USA placement
 */

/* LEVEL_03.REL:0x194860 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float m[16];
} Mat;

typedef struct {
    char pad00[0x24];
    unsigned int id;
    char pad28[0x1C];
} Entry;

typedef struct {
    char pad00[0x34];
    Entry *entries;
    unsigned int count;
} Table;

typedef struct {
    Table *table;
} Models;

typedef struct {
    char pad00[0x18];
    char body[0x24];
    int count;
} Data;

typedef struct {
    char pad00[0x58];
    Data *data;
} Object;

extern Mat D_00230CC0;
extern Vec3 D_00230D88;
extern Models D_0021F410;
extern char D_0023DE60[];

extern int rand(void);
extern float cosf(float x);
extern float sinf(float x);
extern Object *func_07C350(Entry *e, unsigned int variant, Mat *m, int alpha);
extern void func_1E03B8(Object *object, char *body, char *shape, Vec3 *velocity, int flag);

static __inline__ float RandUnit(void)
{
    return rand() * 4.656612873077393e-10f;
}

static __inline__ float RandAngle(void)
{
    return 2.0f * RandUnit() * 3.1415927410125732f;
}

static __inline__ void Circle(Vec3 *v, float angle)
{
    v->x = cosf(angle);
    v->z = sinf(angle);
    v->y = 0.0f;
}

static __inline__ void Sum(Vec3 *d, Vec3 *a, Vec3 *b)
{
    d->x = a->x + b->x;
    d->y = a->y + b->y;
    d->z = a->z + b->z;
}

static __inline__ void BuildAt(Mat *d, Mat *s, Vec3 *pos)
{
    d->m[8] = s->m[8];
    d->m[9] = s->m[9];
    d->m[10] = s->m[10];
    d->m[0] = s->m[0];
    d->m[1] = s->m[1];
    d->m[2] = s->m[2];
    d->m[4] = s->m[4];
    d->m[5] = s->m[5];
    d->m[6] = s->m[6];
    d->m[12] = pos->x;
    d->m[13] = pos->y;
    d->m[14] = pos->z;
    d->m[3] = 0.0f;
    d->m[7] = 0.0f;
    d->m[11] = 0.0f;
    d->m[15] = 1.0f;
}

static __inline__ void ScaleMat(Mat *m, float k)
{
    m->m[8] *= k;
    m->m[9] *= k;
    m->m[10] *= k;
    m->m[0] *= k;
    m->m[1] *= k;
    m->m[2] *= k;
    m->m[4] *= k;
    m->m[5] *= k;
    m->m[6] *= k;
}

static __inline__ Entry *Find(unsigned int id)
{
    unsigned int i;
    Entry *e;

    for (i = 0; i < D_0021F410.table->count; i++) {
        e = &D_0021F410.table->entries[i];
        if (e->id == id)
            return e;
    }
    return 0;
}

static __inline__ Object *Spawn(unsigned int id, unsigned int variant, Mat *m, int alpha)
{
    Entry *e = Find(id);

    if (e == 0)
        return 0;
    return func_07C350(e, variant, m, alpha);
}

void func_194860(Vec3 *pos)
{
    Mat m;
    Vec3 offset;
    Vec3 velocity;
    float angle;
    Object *object;

    BuildAt(&m, &D_00230CC0, pos);
    ScaleMat(&m, RandUnit() * 0.6499999761581421f + 0.10000000149011612f);
    angle = RandAngle();
    offset.x = cosf(angle);
    offset.z = sinf(angle);
    m.m[12] = pos->x + offset.x * 4.0f;
    m.m[14] = pos->z + offset.z * 4.0f;
    angle = RandAngle();
    Circle(&velocity, angle);
    velocity.z *= 0.4000000059604645f;
    velocity.x *= 0.4000000059604645f;
    Sum(&velocity, &D_00230D88, &velocity);
    object = Spawn(0x77643104, 0x27131C21, &m, 0xFF);
    if (object != 0) {
        Data *data = object->data;

        data->count = 0;
        func_1E03B8(object, data->body, D_0023DE60, &velocity, -1);
    }
}
