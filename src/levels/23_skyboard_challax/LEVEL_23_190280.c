/* RAC5 role
 * Symbol: func_190280
 * Name: EmitBoardExhaust
 * Kind: descriptive
 * Subsystem: Skyboard / Exhaust particles
 * Confidence: high
 * Behavior: Handler of the skyboard exhaust. When enabled it picks a random
 *   point on a small sphere, larger when a boost mode is set, adds it to the
 *   position of one of the two nozzles, alternating with the frame number, and
 *   calls the particle functions of the current mode there with the direction
 *   of the nozzle.
 * Evidence: The accepted setup of the board installs this handler.
 *   func_0742B0 returns the matrix of joints 7 and 9, D_001C73B8 is the frame
 *   counter, and func_18FD58, func_18FED8, func_1900D0 and func_18FBD0 create
 *   the particles of modes 2, 1 and 0. That mode 2 is the strongest boost is
 *   assumed.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x190280; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x190280 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 front;
    Vec4 position;
} Matrix;

typedef struct {
    unsigned char enabled;
    unsigned char mode;
} Emitter;

typedef struct {
    char pad00[0x54];
    Emitter *emitter;
} Object;

typedef struct {
    Vec4 position;
    Vec4 direction;
} Nozzle;

extern unsigned int D_001C73B8;
extern int rand(void);
extern float cosf(float angle);
extern float sqrtf(float x);
extern float func_0742B0(Object *object, Matrix *pose, int joint);
extern void func_18FD58(Object *object, Vec3 *position, Vec4 *direction);
extern void func_18FED8(Object *object, Vec3 *position, Vec4 *direction);
extern void func_1900D0(Object *object, Vec3 *position, Vec4 *direction);
extern void func_18FBD0(Object *object, Vec3 *position, Vec4 *direction);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Copy4(Vec4 *d, const Vec4 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
    d->w = s->w;
}

static __inline__ void Add(Vec3 *v, const Vec4 *offset)
{
    v->x += offset->x;
    v->y += offset->y;
    v->z += offset->z;
}

static __inline__ float Sine(float angle, float cosine)
{
    float sine = Sqrt(1.0f - cosine * cosine);

    if (angle < 0.0f) {
        sine = -sine;
    }
    return sine;
}

static __inline__ void RandomDirection(Vec3 *v)
{
    float angle;
    float cosine;
    float sine;
    float radius;

    v->z = (float)rand() * 9.313225746154785e-10f - 1.0f;
    angle = (float)rand() * 2.925836239953128e-9f - 3.1415927f;
    cosine = cosf(angle);
    sine = Sine(angle, cosine);
    radius = Sqrt(1.0f - v->z * v->z);
    v->x = cosine * radius;
    v->y = sine * radius;
}

static __inline__ void Scale(Vec3 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

void func_190280(Object *object)
{
    Emitter *emitter = object->emitter;
    Vec3 point;
    Matrix pose;
    Nozzle left;
    Nozzle right;
    Vec4 *direction;
    float scale;

    if (!emitter->enabled) {
        return;
    }
    scale = 0.02f;
    if (emitter->mode != 0) {
        scale = 0.05f;
    }
    RandomDirection(&point);
    Scale(&point, scale);
    func_0742B0(object, &pose, 7);
    Copy4(&left.position, &pose.position);
    Copy4(&left.direction, &pose.front);
    left.direction.y = pose.front.z;
    left.direction.z = -pose.front.y;
    func_0742B0(object, &pose, 9);
    Copy4(&right.position, &pose.position);
    Copy4(&right.direction, &pose.front);
    right.direction.y = pose.front.z;
    right.direction.z = -pose.front.y;
    if (D_001C73B8 & 1) {
        Add(&point, &left.position);
        direction = &left.direction;
    } else {
        Add(&point, &right.position);
        direction = &right.direction;
    }
    if (emitter->mode == 2) {
        func_18FD58(object, &point, direction);
        func_18FED8(object, &point, direction);
    } else if (emitter->mode == 1) {
        func_1900D0(object, &point, direction);
    } else {
        func_18FBD0(object, &point, direction);
    }
}
