/* RAC5 role
 * Symbol: func_16B5D0
 * Name: PlaceOnRingNearPath
 * Kind: inferred
 * Subsystem: Level 02 / Path placement
 * Confidence: medium
 * Behavior: Finds the path point nearest to a second object, then places the
 *   first object at a random angle on a ring of radius 0.8 around that second
 *   object. It adjusts the resulting height, walks a table of first point
 *   indices to choose the current stage, stores the point index and passes the
 *   point and new position to the path helper.
 * Evidence: func_034758 returns the nearest path point index, func_014AA0
 *   replaces the height with a queried value and func_034730 forwards the
 *   point index. The angle is a rand result scaled to a full turn before cosf
 *   and sinf. The object class and the use of the stage value are unknown.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x16B5D0; one complete USA placement
 */

/* LEVEL_02.REL:0x16B5D0 */
typedef unsigned char u8;

typedef struct {
    char pad00[0x29];
    u8 stageCount;
} Data;

typedef struct {
    char pad00[0x6A8];
    u8 firstPoint[8];
} Level;

typedef struct {
    char pad00[0x54];
    Data *data;
    Level *level;
} Info;

typedef struct {
    char pad00[0x14];
    Info *info;
    char pad18[0x20 - 0x18];
    char path[0x4C - 0x20];
    u8 point;
    char pad4D[0x5B - 0x4D];
    u8 stage;
} Sub;

typedef struct {
    char pad00[0x30];
    float pos[3];
    char pad3C[0x54 - 0x3C];
    Sub *sub;
} Obj;

extern int rand(void);
extern float cosf(float x);
extern float sinf(float x);
extern int func_034758(void *path, float *pos);
extern int func_014AA0(float *pos, float *out, int mode, float f);
extern int func_034730(void *path, float *pos, int point);

static __inline__ void Add3(float *d, float *a, float *b)
{
    d[0] = a[0] + b[0];
    d[1] = a[1] + b[1];
    d[2] = a[2] + b[2];
}

void func_16B5D0(Obj *self, Obj *other)
{
    float v[3];
    Sub *s;
    Level *level;
    u8 *first;
    float *target;
    unsigned int point;
    u8 count;
    u8 i;
    float ang;

    target = other->pos;
    v[1] = 0.0f;
    s = self->sub;
    count = s->info->data->stageCount;
    level = s->info->level;
    point = func_034758(s->path, target);
    first = level->firstPoint;
    ang = (float)rand() * 4.656613e-10f;
    ang = ang + ang;
    ang = ang * 3.1415927f;
    v[0] = cosf(ang);
    v[2] = sinf(ang);
    v[0] = v[0] * 0.8f;
    v[2] = v[2] * 0.8f;
    Add3(self->pos, target, v);
    func_014AA0(self->pos, 0, 1, 0.5f);
    for (i = 1; i < count; i++) {
        if (point >= first[i])
            s->stage = i;
        else
            break;
    }
    s->point = point;
    func_034730(s->path, self->pos, point);
}
