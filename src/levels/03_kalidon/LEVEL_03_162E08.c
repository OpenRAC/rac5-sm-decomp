/* RAC5 role
 * Symbol: func_162E08
 * Name: ActivateDroneShot
 * Kind: descriptive
 * Subsystem: Weapons / Drone shot
 * Confidence: high
 * Behavior: Activates a drone shot. It creates the glow particle and returns
 *   0 when none is free. It then sets the glow colours and widths, places the
 *   glow and creates five sparks in a row along the forward axis, starting
 *   behind the shot, each with a random angle stored as sine and cosine. When
 *   a spark cannot be created, all particles of the shot are released and the
 *   result is 0; otherwise it is 1.
 * Evidence: The class table names the slot Drone01Shot::activate.
 *   func_0937F8 and func_0935B8 allocate particles with the textures of
 *   D_002B2C40, func_163658 places both ends of the glow and func_1630F0
 *   releases the glow and the five sparks. The two cleared words of the object
 *   are not identified.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x162E08; one complete USA placement
 */

/* LEVEL_03.REL:0x162E08 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    int w00;
    char pad04[4];
    unsigned int color;
    Vec3 position;
    float width;
    unsigned int endColor;
    char pad20[0xC];
    float endWidth;
} Glow;

typedef struct {
    int w00;
    char pad04[4];
    unsigned int color;
    Vec3 position;
    float size;
    float sine;
    float cosine;
} Spark;

typedef struct {
    Glow *glow;
    Spark *sparks[5];
} Shot;

typedef struct {
    int w00;
    int w04;
} Info;

typedef struct {
    char pad00[0x20];
    Vec3 forward;
    char pad2C[4];
    Vec3 position;
    char pad3C[0x54 - 0x3C];
    Info *info;
    Shot *shot;
    char pad5C[0x70 - 0x5C];
    int w70;
} Object;

typedef struct {
    char pad00[0x1C];
    unsigned short glow;
    char pad1E[0x1A];
    unsigned short spark;
} Textures;

extern Textures D_002B2C40;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern void *memset(void *p, int c, unsigned int n);
extern Glow *func_0937F8(int group, int count, unsigned int texture, int kind, int flag);
extern Spark *func_0935B8(int group, int count, unsigned int texture, int kind, int flag);
extern void func_1630F0(Object *object);
extern void func_163658(Object *object);

static __inline__ void Scale(Vec3 *d, const Vec3 *a, float k)
{
    d->x = a->x * k;
    d->y = a->y * k;
    d->z = a->z * k;
}

static __inline__ void Add(Vec3 *d, const Vec3 *a, const Vec3 *b)
{
    d->x = a->x + b->x;
    d->y = a->y + b->y;
    d->z = a->z + b->z;
}

static __inline__ void Copy(Vec3 *d, const Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static __inline__ float RandRange(float base, float range)
{
    return (float)rand() * 4.656612873077393e-10f * range + base;
}

static __inline__ void SetAngle(Spark *spark, float angle)
{
    float c = cosf(angle);
    float square = 1.0f - c * c;
    float s = sqrtf(square);

    if (angle < 0.0f)
        s = -s;
    spark->sine = s;
    spark->cosine = c;
}

int func_162E08(Object *object)
{
    Shot *shot = object->shot;
    Info *info = object->info;
    Glow *glow;
    Spark *spark;
    Vec3 position;
    Vec3 step;
    unsigned int i;

    glow = func_0937F8(3, 1, D_002B2C40.glow, 1, 0);
    shot->glow = glow;
    if (glow == 0)
        return 0;
    glow->w00 = 0;
    glow->color = glow->endColor = 0xFFFFFFFF;
    glow->endWidth = glow->width = 0.05f;
    func_163658(object);
    object->w70 = 0;
    info->w04 = 0;
    Scale(&position, &object->forward, -0.375f);
    Add(&position, &object->position, &position);
    Scale(&step, &object->forward, 0.15f);
    memset(shot->sparks, 0, sizeof(shot->sparks));
    for (i = 0; i < 5; i++) {
        spark = func_0935B8(0, 1, D_002B2C40.spark, 1, 0);
        shot->sparks[i] = spark;
        if (spark == 0) {
            func_1630F0(object);
            return 0;
        }
        spark->w00 = 0;
        spark->color = 0x550000FF;
        spark->size = 0.6f;
        SetAngle(spark, RandRange(-3.1415927410125732f, 6.2831854820251465f));
        Copy(&spark->position, &position);
        Add(&position, &position, &step);
    }
    return 1;
}
