/* RAC5 role
 * Symbol: func_16EAA0
 * Name: SpawnDebrisPieces
 * Kind: descriptive
 * Subsystem: Moby / Break effect
 * Confidence: medium
 * Behavior: Copies the matrix of an object, raises its position by the
 *   height of the object's model part and spawns five debris objects of the
 *   class 0xF5EC159C. Each piece gets its part from D_002100E0, keeps its
 *   place relative to the object, and is launched away from the raised centre
 *   in the horizontal plane at a random angle of 45 to 60 degrees upward. The
 *   sound D_001F68AC is played once with its four stored values.
 * Evidence: The search for the class id in the registry D_001F5990 and the
 *   calls of func_076150, func_076A90, func_11B638 and func_1BBC00 are the
 *   same as in LEVEL_01:0x13E430, which spawns three pieces. func_07A5B0 plays
 *   a sound on an object. Which object breaks is not established.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x16EAA0; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x16EAA0 */
typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Vec4 {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct Matrix {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 pos;
} Matrix;

typedef struct Sound {
    char pad00[0x14];
    float volume;
    float pitch;
    float attenuation;
    float range;
} Sound;

typedef struct ClassRecord {
    char pad00[0x24];
    unsigned int id;
    char pad28[0x1C];
} ClassRecord;

typedef struct Registry {
    char pad00[0x34];
    ClassRecord *records;
    unsigned int count;
} Registry;

typedef struct RegistryPointer {
    Registry *p;
} RegistryPointer;

typedef struct Part {
    char pad00[0x28];
    float height;
    char pad2C[8];
} Part;

typedef struct Model {
    char pad00[4];
    Part *parts;
} Model;

typedef struct Launch {
    char pad00[0x24];
    int timer;
} Launch;

typedef struct Object {
    Matrix matrix;
    Model *model;
    unsigned char part;
    char pad45[0x13];
    Launch *launch;
} Object;

extern RegistryPointer D_001F5990;
extern Sound *D_001F68AC;
extern int D_00210098[5];
extern char D_002100C8[];
extern int D_002100E0[5];

extern int rand(void);
extern float cosf(float x);
extern float sinf(float x);
extern float sqrtf(float x);
extern Object *func_076150(ClassRecord *record, int kind, int a, int flags);
extern float func_076A90(Object *from, Object *to, int part);
extern void func_07A5B0(Object *object, Sound *sound, int a, int b, int c, int d, int e, int f, float volume, float pitch, float attenuation, float range);
extern void func_11B638(Object *object, Object *matrix, Object *from);
extern void func_1BBC00(Object *object, Launch *launch, char *settings, Vec3 *direction, int flags);

static __inline__ ClassRecord *FindClass(unsigned int id)
{
    unsigned int i;

    for (i = 0; i < D_001F5990.p->count; i++) {
        if (D_001F5990.p->records[i].id == id)
            return &D_001F5990.p->records[i];
    }
    return 0;
}

static __inline__ Object *Create(unsigned int id, int kind)
{
    ClassRecord *record = FindClass(id);

    if (record == 0)
        return 0;
    return func_076150(record, kind, 0, 0xFF);
}

static __inline__ void SetLength(Vec3 *v, float length)
{
    float s = v->x * v->x + v->z * v->z;

    if (!(s < 2.384185791015625e-07f)) {
        s = length / sqrtf(s);
        v->x = s * v->x;
        v->z = s * v->z;
    }
}

static __inline__ float Random(void)
{
    return rand() * 4.656612873077393e-10f;
}

static __inline__ void SetMatrix(Matrix *m, float zx, float zy, float zz, float zw, float xx, float xy, float xz, float xw, float yx, float yy, float yz, float yw, float wx, float wy, float wz, float ww)
{
    m->forward.x = zx;
    m->forward.y = zy;
    m->forward.z = zz;
    m->forward.w = zw;
    m->right.x = xx;
    m->right.y = xy;
    m->right.z = xz;
    m->right.w = xw;
    m->up.x = yx;
    m->up.y = yy;
    m->up.z = yz;
    m->up.w = yw;
    m->pos.x = wx;
    m->pos.y = wy;
    m->pos.z = wz;
    m->pos.w = ww;
}

void func_16EAA0(Object *object)
{
    Matrix m;
    Vec3 velocity;
    unsigned int i;
    int played;
    float base;
    float range;

    SetMatrix(&m, object->matrix.forward.x, object->matrix.forward.y, object->matrix.forward.z, object->matrix.forward.w,
              object->matrix.right.x, object->matrix.right.y, object->matrix.right.z, object->matrix.right.w,
              object->matrix.up.x, object->matrix.up.y, object->matrix.up.z, object->matrix.up.w,
              object->matrix.pos.x, object->matrix.pos.y, object->matrix.pos.z, object->matrix.pos.w);
    m.pos.y += object->model->parts[object->part].height;
    m.pos.w = 1.0f;
    played = 0;
    base = 0.7853981852531433f;
    range = 0.2617993950843811f;
    for (i = 0; i < 5; i++) {
        Object *spawned = Create(0xF5EC159C, D_00210098[i]);

        if (spawned != 0) {
            float angle;
            float flat;
            Launch *launch;

            func_076A90(object, spawned, D_002100E0[i]);
            func_11B638(spawned, spawned, object);
            velocity.x = spawned->matrix.pos.x - m.pos.x;
            velocity.z = spawned->matrix.pos.z - m.pos.z;
            angle = Random() * range + base;
            flat = cosf(angle);
            SetLength(&velocity, flat);
            velocity.y = sinf(angle);
            launch = spawned->launch;
            launch->timer = 0;
            func_1BBC00(spawned, launch, D_002100C8, &velocity, -1);
            if (D_001F68AC != 0 && !played) {
                func_07A5B0(spawned, D_001F68AC, 0, 0, 0, 0, 0, 1, D_001F68AC->volume, D_001F68AC->pitch, D_001F68AC->attenuation, D_001F68AC->range);
                played = 1;
            }
        }
    }
}
