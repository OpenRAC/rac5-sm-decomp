/* RAC5 role
 * Symbol: func_10F728
 * Name: UpdateGuidedProjectile
 * Kind: inferred
 * Subsystem: Moby / Projectile flight
 * Confidence: medium
 * Behavior: Moves a guided flying object for one frame. It raises one speed
 *   along its own direction, aims the heading at a point that many units ahead
 *   in the space of D_002F3D98, eases the forward axis toward the heading,
 *   completes the other two axes, raises the flight speed up to a limit and
 *   moves the position along the forward axis. It writes a length proportional
 *   to the speed, builds the two scaled world transforms, and when the timer
 *   runs out or an event bit is missing it clears the active word and sets the
 *   state byte to 1.
 * Evidence: func_0E5BB8 eases one vector toward another with a stored state,
 *   func_0EB9C8 completes the axes from a forward and an up vector as in the
 *   accepted LEVEL_15_102428, func_0EC3A0 and func_0ECE10 build and scale the
 *   transforms. LEVEL_15:0x10BD18 is a similar accepted update. What the
 *   object is in the level is not known.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x1109F8
 */

/* LEVEL_15.REL:0x1109F8 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct { float x; float y; float z; } Vec3;
typedef struct { Vec3 row0; Vec3 row1; Vec3 row2; Vec3 position; } Frame;
typedef struct { char pad_00[0x14]; float limit; float gain; char pad_1C[0xC]; float acceleration; char pad_2C[4]; float ratio; } Config;
typedef struct {
    char pad_00[8];
    unsigned char state;
    char pad_09;
    unsigned char events;
    char pad_0B;
    Vec3 direction;
    float speed;
    float spin;
    float timer;
    char pad_24[0x18];
    Frame frame;
    Vec3 local[4];
    Vec3 world[4];
    Vec3 model[4];
    char pad_FC[0x128];
    Vec3 heading;
    float scale;
    char pad_234[4];
    int active;
    float turn;
    char pad_240[0x94];
    Config *config;
    char pad_2D8[0xE0];
    float output;
} Obj;
extern Vec3 D_001700A8;
extern float D_002EFE48;
extern void func_0EC9F8(float *out, int flag, float *m, float x, float y, float z);

extern char D_002F3D98[];
extern float sqrtf(float x);
extern float fabsf(float x);
extern void func_0EABF0(float *out, float *m, float *v);
extern void func_0E5BB8(Vec3 *current, float *state, Vec3 *target, float step, float scale);
extern void func_0EB9C8(Vec3 *right, Vec3 *up, Vec3 *forward, Vec3 *reference, Vec3 *fallback);
extern void func_0EC3A0(float *out, float *parent, float *local);
extern void func_0ECE10(int flag, float *v, float m0, float m1, float m2);

static __inline__ void Sub3(Vec3 *r, Vec3 *a, Vec3 *b)
{
    r->x = a->x - b->x;
    r->y = a->y - b->y;
    r->z = a->z - b->z;
}

static __inline__ float Dot(Vec3 *a, Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Scale3(Vec3 *r, float k, Vec3 *a)
{
    r->x = k * a->x;
    r->y = k * a->y;
    r->z = k * a->z;
}

static __inline__ void Steer4(Obj *o, Vec3 *heading, char *basis)
{
    Vec3 v;
    Vec3 t;
    Vec3 d;
    float square;
    float inverse;

    o->speed += o->config->acceleration;
    Scale3(&v, o->speed, &o->direction);
    func_0EABF0(&t.x, (float *)basis, &v.x);
    Sub3(&d, &t, &o->world[3]);
    square = Dot(&d, &d);
    if (!(square < 2.384185791015625e-07f)) {
        inverse = 1.0f / sqrtf(square);
        Scale3(heading, inverse, &d);
    }
}

static __inline__ void Copy(Vec3 *r, const Vec3 *a)
{
    r->x = a->x;
    r->y = a->y;
    r->z = a->z;
}

static __inline__ float Min(float a, float b)
{
    return (a + b - fabsf(b - a)) * 0.5f;
}

static __inline__ void AddScaled(Vec3 *r, const Vec3 *a, const Vec3 *b, float k)
{
    r->x = a->x + b->x * k;
    r->y = a->y + b->y * k;
    r->z = a->z + b->z * k;
}

/* Completes a frame from its forward and up vectors. */
static __inline__ void SetAxes(Frame *frame, Vec3 *forward, Vec3 *up)
{
    func_0EB9C8(&frame->row0, &frame->row1, forward, up, &frame->row0);
    Copy(&frame->row2, forward);
}

void func_10F728(Obj *o)
{
    float size;
    Config *c = o->config;
    char *basis = D_002F3D98;

    Steer4(o, &o->heading, basis);
    func_0E5BB8(&o->frame.row2, &o->turn, &o->heading, (0.1666666716337204f * STEP), 0.8464816808700562f);
    SetAxes(&o->frame, &o->frame.row2, (Vec3 *)(basis + 0xC));
    o->spin = Min(o->spin + c->gain, c->limit);
    AddScaled(&o->frame.position, &o->frame.position, &o->frame.row2, o->spin);
    o->output = o->spin * c->ratio * 0.5f;
    func_0EC3A0(&o->world[0].x, &o->local[0].x, &o->frame.row0.x);
    func_0ECE10(0, &o->world[0].x, o->scale, o->scale, o->scale);
    size = D_002EFE48;
    func_0EC9F8(&o->model[0].x, 0, &o->world[0].x, D_001700A8.x, D_001700A8.y, D_001700A8.z);
    func_0ECE10(0, &o->model[0].x, size, size, size);
    o->timer -= 1.0f;
    if (!(o->events & 2) || o->timer < 0.0f) {
        o->active = 0;
        o->state = 1;
    }
}
