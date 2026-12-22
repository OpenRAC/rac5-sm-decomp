/* RAC5 role
 * Symbol: func_163198
 * Name: UpdateDroneShot
 * Kind: descriptive
 * Subsystem: Moby classes / Drone01Shot
 * Confidence: high
 * Behavior: Per-frame update of a shot fired by a drone. After five seconds
 *   it is removed. Otherwise it advances along its forward vector by speed
 *   times the elapsed time, adds the distance to its total, and places its
 *   five trail pieces at even spacing from its tail. When func_163710 reports
 *   a hit it emits five sparks in random directions, unless the result is 4,
 *   and removes the shot.
 * Evidence: The class table names this slot Drone01Shot::update. The elapsed
 *   time arrives as a float argument, the random directions are unit vectors
 *   built from two random numbers with cosf and sqrtf, and func_0DC028
 *   receives position, direction, colors and sizes. The meanings of the result
 *   codes of func_163710 are only partly known.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x163198; one complete USA placement
 */

/* LEVEL_03.REL:0x163198 */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    char pad00[0xC];
    float travelled;
    char pad10[4];
    float speed;
} ShotData;

typedef struct {
    char pad00[0xC];
    Vec4 position;
} Trail;

typedef struct {
    int pad00;
    Trail *pieces[5];
} ShotLinks;

typedef struct {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
    char pad40[0x54 - 0x40];
    ShotData *data;
    ShotLinks *links;
    char pad5C[8];
    unsigned int flags;
    char pad68[8];
    float age;
} Shot;

extern float sqrtf(float x);
extern float cosf(float x);
extern int rand(void);
extern void func_07C468(Shot *shot, int notify);
extern void func_0DC028(int first, Vec4 *position, Vec4 *velocity, float f0, float f1, float f2, unsigned int c0,
                        unsigned int c1, float f3, float f4, int a, float f5, int b, int c);
extern void func_163658(Shot *shot);
extern int func_163710(Shot *shot);

static __inline__ void Copy3(Vec4 *out, const Vec4 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

static __inline__ void Copy4(Vec4 *out, const Vec4 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
    out->w = a->w;
}

static __inline__ void Scale(Vec4 *out, const Vec4 *a, float scale)
{
    out->x = scale * a->x;
    out->y = scale * a->y;
    out->z = scale * a->z;
}

static __inline__ void Add(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void RandomDirection(Vec4 *out)
{
    float angle;
    float x;
    float y;
    float radius;

    out->z = (float)rand() * 9.313226e-10f - 1.0f;
    angle = (float)rand() * 2.9258362e-09f - 3.1415927f;
    x = cosf(angle);
    y = Sqrt(1.0f - x * x);
    if (angle < 0.0f)
        y = -y;
    radius = Sqrt(1.0f - out->z * out->z);
    out->x = x * radius;
    out->y = y * radius;
}

void func_163198(Shot *shot, float elapsed)
{
    ShotData *data;
    ShotLinks *links;
    Vec4 step;
    Vec4 point;
    Vec4 spacing;
    Vec4 start;
    Vec4 direction;
    unsigned int i;
    unsigned char n;
    int hit;

    data = shot->data;
    links = shot->links;
    if (shot->flags & 1) {
        shot->age += elapsed;
        if (shot->age >= 5.0f) {
            func_07C468(shot, 1);
            return;
        }
        Scale(&step, &shot->forward, data->speed * elapsed);
        Add(&shot->position, &shot->position, &step);
        data->travelled += data->speed * elapsed;
        func_163658(shot);
        Scale(&point, &shot->forward, -0.375f);
        Add(&point, &shot->position, &point);
        Scale(&spacing, &shot->forward, 0.15f);
        for (i = 0; i < 5; i++) {
            Copy3(&links->pieces[i]->position, &point);
            Add(&point, &point, &spacing);
        }
        hit = func_163710(shot);
        if (hit != -1) {
            if (hit != 4) {
                for (n = 0; n < 5; n++) {
                    Copy4(&start, &shot->position);
                    RandomDirection(&direction);
                    func_0DC028(0, &start, &direction, 0.1f, 0.5f, 0.03f, 0xFF0000FF, 0xFFFFFF, 0.001f, 1.0f, 0, 1.0f,
                                3, 0);
                }
            }
            func_07C468(shot, 1);
        }
    }
}
