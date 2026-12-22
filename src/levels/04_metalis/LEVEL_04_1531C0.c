/* RAC5 role
 * Symbol: func_1531C0
 * Name: SpawnDebrisBurst
 * Kind: descriptive
 * Subsystem: Effects / Debris
 * Confidence: medium
 * Behavior: Copies the object matrix with a unit position w, plays impact
 *   effect 7 and applies an area query around the position, then spawns three
 *   objects of one class at that matrix. Each gets a unit launch direction
 *   built from a table offset and a random elevation between 45 and 60
 *   degrees. Returns nothing.
 * Evidence: func_0F6E68, func_13D9E0 and the class lookup through D_002201B0
 *   with func_07F9D0 are followed by three func_1E6140 calls that use
 *   D_00236468 and offsets from D_00236480. The exact object and the meaning
 *   of the first argument, passed on to func_13D9E0, are unknown.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x1531C0; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x1531C0 */
extern int rand(void);
extern float cosf(float);
extern float sinf(float);
extern float sqrtf(float);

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

typedef struct Mat4 {
    Vec4 right;
    Vec4 up;
    Vec4 forward;
    Vec4 position;
} Mat4;

typedef struct ClassRec {
    unsigned char pad00[0x24];
    unsigned int id;
    unsigned char pad28[0x1C];
} ClassRec;

typedef struct ClassTable {
    unsigned char pad00[0x34];
    ClassRec *records;
    unsigned int count;
} ClassTable;

typedef struct Mob {
    unsigned char pad00[0x58];
    void *body;
} Mob;

extern ClassTable *D_002201B0;
extern int D_00236440[3];
extern char D_00236468[];
extern Vec3 D_00236480[3];

extern void func_0F6E68(unsigned int index, Vec4 *pos);
extern unsigned int func_13D9E0(Vec4 *pos, int idx, Mat4 *skip, int x, int y, int p6, int p7, int p8, float radius);
extern Mob *func_07F9D0(ClassRec *cls, int a, Mat4 *at, int c);
extern void func_1E6140(Mob *m, void *body, char *name, Vec3 *vel, int arg4);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ float RandRange(float low, float range)
{
    return (float)rand() * 4.656612873077393e-10f * range + low;
}

static __inline__ ClassRec *FindClass(unsigned int id)
{
    unsigned int i;

    for (i = 0; i < D_002201B0->count; i++) {
        if (D_002201B0->records[i].id == id) {
            return &D_002201B0->records[i];
        }
    }
    return 0;
}

static __inline__ Mob *SpawnClass(unsigned int id, int a, Mat4 *at)
{
    ClassRec *cls = FindClass(id);

    if (cls == 0) {
        return 0;
    }
    return func_07F9D0(cls, a, at, 0xFF);
}

static __inline__ void SetLength2D(Vec3 *v, float len)
{
    float s = v->x * v->x + v->z * v->z;
    if (!(s < 2.384185791015625e-07f)) {
        s = len / Sqrt(s);
        v->x = s * v->x;
        v->z = s * v->z;
    }
}

static __inline__ void Copy(Vec3 *to, Vec3 *from)
{
    to->x = from->x;
    to->y = from->y;
    to->z = from->z;
}

static __inline__ void Normalize(Vec3 *v)
{
    float s = v->x * v->x + v->y * v->y + v->z * v->z;
    if (!(s < 2.384185791015625e-07f)) {
        float scale = 1.0f / Sqrt(s);
        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

static __inline__ void Launch(Mob *m, char *name, Vec3 *vel)
{
    func_1E6140(m, m->body, name, vel, -1);
}

void func_1531C0(int arg, Mat4 *obj)
{
    Mat4 at;
    Vec3 vel;
    unsigned int i;
    Mob *m;
    float ang;

    at.forward.x = obj->forward.x;
    at.forward.y = obj->forward.y;
    at.forward.z = obj->forward.z;
    at.forward.w = obj->forward.w;
    at.right.x = obj->right.x;
    at.right.y = obj->right.y;
    at.right.z = obj->right.z;
    at.right.w = obj->right.w;
    at.up.x = obj->up.x;
    at.up.y = obj->up.y;
    at.up.z = obj->up.z;
    at.up.w = obj->up.w;
    at.position.x = obj->position.x;
    at.position.y = obj->position.y;
    at.position.z = obj->position.z;
    at.position.w = 1.0f;
    func_0F6E68(7, &obj->position);
    func_13D9E0(&at.position, 0x9D, obj, arg, 6, 0x129, 0x101, 0x36, 2.0f);
    for (i = 0; i < 3; i++) {
        m = SpawnClass(0x0C5C9CADU, D_00236440[i], &at);
        if (m != 0) {
            Copy(&vel, &D_00236480[i]);
            ang = RandRange(0.7853981852531433f, 0.2617993950843811f);
            SetLength2D(&vel, cosf(ang));
            vel.y = sinf(ang);
            Normalize(&vel);
            Launch(m, D_00236468, &vel);
        }
    }
}
