/* RAC5 role
 * Symbol: func_1682A8
 * Name: ResolveShotSegment
 * Kind: descriptive
 * Subsystem: Combat / Player turret shot
 * Confidence: medium
 * Behavior: Tests the segment a shot travelled in this frame. When
 *   func_01E550 reports a contact that is not one of the two skipped objects,
 *   it moves the shot to 85 percent of the contact distance, lets func_167CD8
 *   strike objects along the segment, and ends the shot with an effect
 *   oriented along the contact normal. Otherwise it ends the shot facing
 *   backwards when func_167CD8 struck an object. It returns 1 when the shot
 *   ended and 0 when it goes on.
 * Evidence: func_01E550 fills a contact with a normal, an object and a kind,
 *   func_167CD8 walks the same two points looking for objects with a hit
 *   callback, and func_168188 spawns the break effect and releases the object.
 *   The two skipped objects come from the state at offset 0x58. The meaning of
 *   contact kind 2 is still unknown.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x1682A8; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x1682A8 */
typedef struct Object Object;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec;

typedef struct {
    Vec right;
    Vec up;
    Vec at;
    Vec pos;
} Mat;

typedef struct {
    char pad_00[4];
    Object *skip[2];
} State;

struct Object {
    Vec direction;
    char pad_10[0x20];
    Vec position;
    char pad_40[0x18];
    State *state;
};

typedef struct {
    Vec normal;
    Object *object;
    int kind;
    char pad_18[8];
} Contact;

extern "C" {
extern Vec D_001CDF48;

extern float sqrtf(float x);
extern int func_01E550(float distance, float *output, Contact *contact, Vec *origin, Vec *direction, unsigned int filter_mask, unsigned int filter_value, unsigned int reject_flags);
extern int func_167CD8(Object *object, Vec origin, Vec destination);
extern void func_168188(Object *object, Mat *frame);
int func_1682A8(Object *object, Vec from, Vec to, float length);
}

static inline void Subtract(Vec *d, Vec *a, Vec *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static inline void Add(Vec *d, Vec *a, Vec *b)
{
    d->x = a->x + b->x;
    d->y = a->y + b->y;
    d->z = a->z + b->z;
}

static inline void Scale(Vec *d, float k, Vec *a)
{
    d->x = k * a->x;
    d->y = k * a->y;
    d->z = k * a->z;
}

static inline void Copy(Vec *d, Vec *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
    d->w = s->w;
}

static inline void Copy3(Vec *d, Vec *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static inline void Neg(Vec *d, Vec *s)
{
    d->x = -s->x;
    d->y = -s->y;
    d->z = -s->z;
}

static inline float Sqrt(float x)
{
    return sqrtf(x);
}

static inline void Normalize(Vec *v)
{
    float square;
    float length;
    float inverse;

    square = v->x * v->x + v->y * v->y + v->z * v->z;
    if (square < 2.3841858e-07f)
        return;
    length = Sqrt(square);
    inverse = 1.0f / length;
    v->x = v->x * inverse;
    v->y = v->y * inverse;
    v->z = v->z * inverse;
}

static inline void Cross(Vec *d, Vec *a, Vec *b)
{
    d->x = a->y * b->z - a->z * b->y;
    d->y = a->z * b->x - a->x * b->z;
    d->z = a->x * b->y - a->y * b->x;
}

static inline void Orient(Mat *m)
{
    Cross(&m->right, &D_001CDF48, &m->at);
    m->right.w = 0.0f;
    Normalize(&m->right);
    Cross(&m->up, &m->at, &m->right);
    m->up.w = 0.0f;
}

int func_1682A8(Object *object, Vec from, Vec to, float length)
{
    Vec delta;
    Contact hit;
    float distance;
    Object **skip;

    skip = object->state->skip;
    Subtract(&delta, &to, &from);
    if (func_01E550(length, &distance, &hit, &from, &object->direction, 0x28, 0, 0) != 0
        && (hit.kind != 2 || (hit.object != skip[0] && hit.object != skip[1]))) {
        Vec step;
        Mat frame;

        Scale(&step, distance * 0.85f, &delta);
        Add(&object->position, &from, &step);
        func_167CD8(object, from, to);
        Copy(&frame.pos, &object->position);
        Copy3(&frame.at, &hit.normal);
        Orient(&frame);
        func_168188(object, &frame);
        return 1;
    }
    if (func_167CD8(object, from, to) != 0) {
        Mat frame;

        Copy(&frame.pos, &object->position);
        Neg(&frame.at, &object->direction);
        Normalize(&frame.at);
        Orient(&frame);
        func_168188(object, &frame);
        return 1;
    }
    return 0;
}
