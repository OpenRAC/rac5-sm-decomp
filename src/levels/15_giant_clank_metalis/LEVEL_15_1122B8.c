/* RAC5 role
 * Symbol: func_1122B8
 * Name: UpdateFlightPhase
 * Kind: descriptive
 * Subsystem: Giant Clank / Timed flight
 * Confidence: medium
 * Behavior: Advances the progress of a flight by its step. While it is below
 *   one the position is the origin plus the flight vector times an eased
 *   distance. Once the turn time has started it calls func_0FCE88 one time,
 *   eases the turn amount, turns the base matrix by the swing angle and then
 *   about an axis by up to half a turn, stores the result and sets the fade to
 *   one minus the amount. When the progress reaches one it puts the object at
 *   the end point, calls the leave callback of the current phase, sets phase 3
 *   and calls its enter callback.
 * Evidence: D_00170328 points to 0x1C-byte phase records with callbacks at
 *   0x08 and 0x0C, func_0ED250 rotates two basis vectors by a sine and cosine,
 *   func_0ECE88 rotates about an axis and func_0E96C8 copies the matrix. What
 *   the object is in the level is not established.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x1122B8, LEVEL_21.REL + 0x1122B8; 2
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x1122B8 */
typedef struct Obj Obj;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 r[3];
} Mat3;

typedef struct {
    char pad00[8];
    void (*enter)(Obj *o);
    void (*leave)(Obj *o);
    char pad10[0xC];
} Phase;

typedef struct {
    Phase phases[4];
} PhaseTable;

struct Obj {
    char pad00[4];
    int phase;
    float t;
    float step;
    float easeIn;
    float easeOut;
    float length;
    Vec3 delta;
    Mat3 basis;
    unsigned char started;
    char pad4D[3];
    float turnStart;
    float turnRate;
    Vec3 axis;
    float swing;
    char pad68[0x14];
    Mat3 rot;
    Vec3 pos;
    char padAC[0x64];
    char ring[0x110];
    Vec3 origin;
    char pad22C[0xA0];
    float fade;
};

typedef struct {
    PhaseTable *table;
} PhaseSlot;

extern PhaseSlot D_00170328;

extern float floorf(float x);
extern float cosf(float x);
extern float sqrtf(float x);
extern char *func_0FCE88(char *ring, void (*callback)(void *out, void *entry, float weight), float time);
extern void func_0FD0E0(void *out, void *entry, float weight);
extern void func_0ED250(Vec3 *a0, Vec3 *a1, Vec3 *a2, Vec3 *a3, float s, float t);
extern void func_0ECE88(Mat3 *out, Mat3 *in, int unused, float x, float y, float z, float s, float c);
extern void func_0E96C8(float *a0, float *a1);

static __inline__ void Add3(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void AddScaled3(Vec3 *out, Vec3 *a, Vec3 *b, float k)
{
    out->x = a->x + b->x * k;
    out->y = a->y + b->y * k;
    out->z = a->z + b->z * k;
}

static __inline__ void Copy3(Vec3 *out, Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ float EaseDistance(float t, float length, float in, float out)
{
    float s = t * length;

    if (in * length <= length - s)
        return s + s;
    return 1.0f - (1.0f - t) * out * (length - s);
}

static __inline__ float EaseInOut(float a)
{
    float b;

    if (a < 0.5f)
        return (a + a) * a;
    b = 1.0f - a;
    return 1.0f - (b + b) * b;
}

static __inline__ float WrapAngle(float a)
{
    return a - floorf(a * 0.15915493667125702f + 0.5f) * 6.2831854820251465f;
}

static __inline__ void RotateBasis(Mat3 *m, Mat3 *basis, float angle)
{
    float c = cosf(angle);
    float s = sqrtf(1.0f - c * c);

    if (angle < 0.0f)
        s = -s;
    func_0ED250(&m->r[0], &m->r[1], &basis->r[0], &basis->r[1], s, c);
    Copy3(&m->r[2], &basis->r[2]);
}

static __inline__ void RotateAxis(Mat3 *m, Vec3 *axis, float angle)
{
    float c = cosf(angle);
    float s = sqrtf(1.0f - c * c);

    if (angle < 0.0f)
        s = -s;
    func_0ECE88(m, m, 0, axis->x, axis->y, axis->z, s, c);
}

void func_1122B8(Obj *o)
{
    Mat3 m;
    float t;
    float a;
    float amount;
    float swing;
    float turn;

    t = o->t + o->step;
    if (1.0f <= t) {
        Add3(&o->pos, &o->origin, &o->delta);
        if (D_00170328.table->phases[o->phase].leave != 0)
            D_00170328.table->phases[o->phase].leave(o);
        o->phase = 3;
        if (D_00170328.table->phases[3].enter != 0)
            D_00170328.table->phases[3].enter(o);
    } else {
        o->t = t;
        AddScaled3(&o->pos, &o->origin, &o->delta, EaseDistance(t, o->length, o->easeIn, o->easeOut));
        a = t * o->turnRate + o->turnStart;
        if (0.0f <= a) {
            if (o->started == 0) {
                o->started = 1;
                func_0FCE88(o->ring, func_0FD0E0, 0.095238097012043f);
            }
            amount = EaseInOut(a);
            swing = WrapAngle(o->swing * amount);
            turn = amount * 3.1415927410125732f;
            RotateBasis(&m, &o->basis, swing);
            RotateAxis(&m, &o->axis, turn);
            func_0E96C8((float *)&o->rot, (float *)&m);
            o->fade = 1.0f - amount;
        }
    }
}
