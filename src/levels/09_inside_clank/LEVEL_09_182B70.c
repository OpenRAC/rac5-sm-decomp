/* RAC5 role
 * Symbol: func_182B70
 * Name: ActivateRailSpark
 * Kind: descriptive
 * Subsystem: Objects / Rail spark
 * Confidence: medium
 * Behavior: Activates a spark that follows a rail. It returns 0 when the
 *   object has no path. Otherwise it places the object at its start point,
 *   stores a target point one unit further towards the next path point, which
 *   wraps to the first point at the end, and stores its speed. It scales a
 *   rate to one frame of thirty and, when asked, finds the ground and stores
 *   the height above it; no ground gives the result 0. The shared handle of
 *   all sparks is created once. The result is 1.
 * Evidence: The class table names the slot Lvl09Spark::activate. sqrtf
 *   normalizes the segment, func_01F960 returns the ground height and
 *   func_0930A0 with func_093278 build and register the key stored in
 *   D_001F254C, with func_183588 as its callback. What the shared handle draws
 *   or plays is not established.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x182B70; one complete USA placement
 */

/* LEVEL_09.REL:0x182B70 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    char pad00[4];
    Vec4 *points;
    char pad08[0x0C];
    unsigned short count;
} Path;

typedef struct {
    Path *path;
    unsigned char kind;
    char pad05[3];
    float rate;
    unsigned char onGround;
    unsigned char start;
} Info;

typedef struct {
    float speed;
    Vec3 target;
    float height;
    float f14;
    unsigned char index;
    unsigned char b19;
    unsigned char b1A;
} State;

typedef struct {
    char pad00[0x20];
    Vec3 velocity;
    char pad2C[4];
    Vec3 position;
    char pad3C[0x54 - 0x3C];
    Info *info;
    State *state;
    char pad5C[0x76 - 0x5C];
    unsigned char b76;
} Object;

typedef struct {
    Vec3 normal;
    int surface;
    void *object;
    int kind;
    int pad18[2];
} Contact;

extern int D_001F254C;
extern unsigned int D_001F2550;
extern unsigned int D_0027F55C;

extern float sqrtf(float x);
extern int func_01F960(float *height, Contact *contact, const Vec3 *position, int mask, int value, float range);
extern void func_0930A0(unsigned int *record, unsigned int first, unsigned int second, int third, int fourth, int fifth, unsigned int sixth);
extern int func_093278(const void *record);
extern int func_183588(void *vertices, int capacity, void *list);

static __inline__ float Dot(const Vec3 *a, const Vec3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float Length(const Vec3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void Copy(Vec3 *d, const Vec4 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ void Sub(Vec3 *d, const Vec4 *a, const Vec4 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static __inline__ void Add(Vec3 *d, const Vec3 *a, const Vec4 *b)
{
    d->x = a->x + b->x;
    d->y = a->y + b->y;
    d->z = a->z + b->z;
}

static __inline__ void Normalize(Vec3 *v)
{
    float square = Dot(v, v);
    float scale;

    if (!(square < 2.384185791015625e-07f)) {
        scale = 1.0f / sqrtf(square);
        v->x = v->x * scale;
        v->y = v->y * scale;
        v->z = v->z * scale;
    }
}

static __inline__ int FindGround(const Vec3 *position, float *height)
{
    Contact contact;

    return func_01F960(height, &contact, position, 0, 0, 10.0f);
}

static __inline__ int CreateShared(void)
{
    unsigned int record[8];

    D_001F2550 = (D_001F2550 & 0xF800FFFF) | (D_0027F55C << 16);
    func_0930A0(record, D_001F2550, (unsigned int)func_183588, 0x10, 0, -1, 0);
    return func_093278(record);
}

int func_182B70(Object *object)
{
    Info *info = object->info;
    State *state = object->state;
    Path *path = info->path;
    Vec4 *from;
    Vec4 *to;
    int next;
    float height;

    if (path == 0)
        return 0;
    state->index = info->start;
    from = &path->points[state->index];
    to = path->points;
    next = state->index + 1;
    if (next < path->count)
        to = &path->points[next];
    Copy(&object->position, from);
    Sub(&state->target, to, from);
    Normalize(&state->target);
    Add(&state->target, &state->target, from);
    state->speed = Length(&object->velocity);
    object->b76 = info->kind;
    info->rate = info->rate * 0.03333333507180214f;
    if (info->onGround) {
        if (FindGround(&object->position, &height) == 0)
            return 0;
        state->height = object->position.y - height + 0.1f;
    }
    state->b1A = 0;
    state->b19 = 1;
    if (D_001F254C == 0) {
        D_001F254C = CreateShared();
    }
    state->f14 = 0.0f;
    return 1;
}
