/* RAC5 role
 * Symbol: func_18A400
 * Name: EmitObjectStrands
 * Kind: descriptive
 * Subsystem: Effects / Strands
 * Confidence: medium
 * Behavior: For each of ten strands of an object it turns two stored vectors
 *   by their own cosine and sine three times and passes one point per turn to
 *   func_0F8430. A point is built from a sideways offset that differs per
 *   strand, the two turned vectors and a height that rises with each step, and
 *   func_137108 moves it by the object matrix. The last point of every strand
 *   is stored with the object in the list at D_003E5BF8 and the count at
 *   D_00250B00 goes up by one.
 * Evidence: func_137108 is the accepted product of a matrix and a point, and
 *   func_0F8430 the accepted source that appends points to a strand record.
 *   func_0274E8 returns a factor between 0.7 and 1.0 that sets the height
 *   step. What the list is used for is not shown in this body.
 * Scope: SCES_550.19, LEVEL_08.REL + 0x18B740
 */

/* LEVEL_08.REL:0x18B740 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
    float c;
    float s;
} Turn;

typedef struct {
    char pad_00[0x20];
    Turn a;
    Turn b;
    char pad_40[0x14];
} Strand;

typedef struct {
    float scale;
    Strand strands[10];
} Base;

typedef struct {
    Vec3 pos;
    char pad_0C[0x4C];
    Base *base;
} Obj;

typedef struct {
    Vec3 p;
    Vec3 q;
    float r;
    float s;
} Point;

typedef struct {
    Vec3 pos;
    Obj *owner;
    int pad_10;
} Slot;

extern int D_00250B00;
extern Slot D_003E5BF8[];
extern float func_0274E8(void);
extern void func_137108(Vec3 *out, Obj *m, Vec3 *v);
extern void func_0F8430(Strand *n, Point *in, int flag);

static __inline__ void Copy3(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void Rotate(Turn *t)
{
    float c = t->c;
    float s = t->s;
    float x = t->x;
    float y = t->y;
    float turned;

    turned = c * y + s * x;
    t->x = c * x - s * y;
    y = turned;
    t->y = y;
}

static __inline__ void Append(int *count, const Vec3 *pos, Obj *owner)
{
    Copy3(&D_003E5BF8[*count].pos, pos);
    D_003E5BF8[*count].owner = owner;
    (*count)++;
}

void func_18A400(Obj *obj)
{
    Point point;
    Base *base;
    Strand *strand;
    float length;
    float scale;
    float offset;
    unsigned int i;
    unsigned int j;
    unsigned int count;

    base = obj->base;
    count = 3;
    length = func_0274E8() * (1.3333333730697632f * STEP);
    scale = length / 3.0f / base->scale;
    offset = -0.25f;
    for (i = 0; i < 10; i++) {
        point.s = 0.0f;
        strand = &base->strands[i];
        for (j = 0; j < count; j++) {
            Copy3(&point.q, &obj->pos);
            Rotate(&strand->a);
            Rotate(&strand->b);
            point.p.x = offset + strand->b.x;
            point.p.y = strand->a.x;
            point.p.z = 0.5f - (float)(count - j) * scale;
            func_137108(&point.p, obj, &point.p);
            point.r = 1.0f;
            func_0F8430(strand, &point, 0);
        }
        Append(&D_00250B00, &point.p, obj);
        offset += 0.0555555559694767f;
    }
}
