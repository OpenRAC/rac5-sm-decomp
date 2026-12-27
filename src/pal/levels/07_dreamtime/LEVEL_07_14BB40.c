/* RAC5 role
 * Symbol: func_14BB40
 * Name: SpawnBlasterShot
 * Kind: descriptive
 * Subsystem: Weapons / Blaster
 * Confidence: high
 * Behavior: Looks up the class with key 0x56F654E and creates an object from
 *   it with a matrix made of the direction, a fixed up vector, their cross
 *   product and the start position. If creation succeeds it stores the
 *   direction scaled by the computed speed, the range, a random phase between
 *   0 and one turn and the caller's identifiers in the launch record, and
 *   copies the position. It returns the new object or null.
 * Evidence: The key 0x056F654E belongs to the class BlasterShot in the class
 *   callback table. The speed is D_0021B514 times the range divided by about
 *   5, and func_07E6D8 creates an object from a class entry and a matrix. The
 *   roles of the integer arguments are not established.
 * Scope: SCES_550.19, LEVEL_07.REL + 0x14CE48
 */

/* LEVEL_07.REL:0x14CE48 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    char pad00[0x24];
    int key;
    char pad28[0x1C];
} Def;

typedef struct {
    char pad00[0x34];
    Def *defs;
    unsigned int count;
} Table;

typedef struct {
    char pad00[4];
    int w04;
    float speed;
    int w0C;
    float velocity[3];
    int w1C;
    float range;
    char b24;
    char pad25[0x73];
    float phase;
    float f9C;
} Launch;

typedef struct {
    char pad00[0x30];
    float pos[4];
    char pad40[5];
    char state;
    char pad46[0x12];
    Launch *launch;
    char pad5C[0x14];
    int w70;
} Obj;

extern Table *D_0021B090;
extern float D_0022CB88[3];
extern float D_0021B514;

extern int rand(void);
extern Obj *func_07E6D8(Def *def, int a1, float *matrix, int a3);

static __inline__ float RandomFloat(float range)
{
    return (float)rand() * 4.656612873077393e-10f * range;
}

static __inline__ void Scale3(float *d, const float *a, float k)
{
    d[0] = k * a[0];
    d[1] = k * a[1];
    d[2] = k * a[2];
}

static __inline__ void Copy3(float *d, const float *a)
{
    d[0] = a[0];
    d[1] = a[1];
    d[2] = a[2];
}

static __inline__ void Copy4(float *d, const float *a)
{
    d[0] = a[0];
    d[1] = a[1];
    d[2] = a[2];
    d[3] = a[3];
}

static __inline__ void Cross(float *d, const float *a, const float *b)
{
    d[0] = a[1] * b[2] - a[2] * b[1];
    d[1] = a[2] * b[0] - a[0] * b[2];
    d[2] = a[0] * b[1] - a[1] * b[0];
}

static __inline__ Def *FindDef(int key)
{
    Table *table = D_0021B090;
    unsigned int i;

    for (i = 0; i < table->count; i++)
        if (table->defs[i].key == key)
            return &table->defs[i];
    return 0;
}

static __inline__ Obj *Spawn(int key, float *matrix)
{
    Def *def = FindDef(key);

    if (!def)
        return 0;
    return func_07E6D8(def, 0, matrix, 0xFF);
}

Obj *func_14BB40(int a0, float *pos, float *dir, int a3, unsigned short a4, unsigned char a5, float unused,
                 float range)
{
    float matrix[16];
    float speed;
    Obj *o;
    Launch *launch;

    speed = D_0021B514 * range / (5.0000996589660645f / STEP);
    Copy3(&matrix[8], dir);
    Copy3(&matrix[4], D_0022CB88);
    Cross(matrix, D_0022CB88, dir);
    Copy4(&matrix[12], pos);
    matrix[3] = 0.0f;
    matrix[7] = 0.0f;
    matrix[11] = 0.0f;
    o = Spawn(0x56F654E, matrix);
    if (o) {
        launch = o->launch;
        Scale3(launch->velocity, dir, speed);
        o->state = 1;
        o->w70 = 0;
        launch->w04 = a3;
        launch->b24 = a5;
        launch->w0C = a0;
        launch->w1C = a4;
        launch->range = range;
        launch->speed = speed;
        launch->phase = RandomFloat(6.2831854820251465f);
        launch->f9C = speed;
        Copy4(o->pos, pos);
    }
    return o;
}
