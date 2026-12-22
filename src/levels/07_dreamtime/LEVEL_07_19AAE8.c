/* RAC5 role
 * Symbol: func_19AAE8
 * Name: SetupGuardBeamLevel
 * Kind: descriptive
 * Subsystem: Guard beam / Level setup
 * Confidence: medium
 * Behavior: Fills two shared volumes of two parts each for the guard beam
 *   class and links them to the class record. The first part has kind 5,
 *   position (0, 1.5, 0) and size (3, 2.5, 0.1). The second is a copy placed
 *   at z -1, and the second volume is a copy of the first. It then looks up
 *   one sound by its signature, sets three of its values to 8, 2 and 0.5, and
 *   builds two packet words from the table D_002AD6C0.
 * Evidence: Lvl07GuardBeam names this function as its level_setup callback.
 *   The accepted func_12D068 returns a sound for a signature. The accepted
 *   LEVEL_03:0x18DF40 builds the same two packet words. The meaning of kind 5
 *   and of the three sound values is not established.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x19AAE8; one complete USA placement
 */

/* LEVEL_07.REL:0x19AAE8 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    int kind;
    Vec3 pos;
    float w10;
    Vec3 size;
    float w20;
    float w24;
} Part;

typedef struct {
    Part part[2];
} Shape;

typedef struct {
    unsigned char count;
    Shape *shape;
} Volume;

typedef struct {
    char pad00[0xC];
    Volume *body;
    Volume *beam;
} Class;

typedef struct {
    char pad00[4];
    Class *cls;
} Obj;

typedef struct {
    char pad00[0x14];
    float f14;
    float f18;
    float f1C;
} Sound;

typedef struct {
    char pad00[0x40];
    unsigned int first;
} Packet;

typedef struct {
    char pad00[0x34];
    int id34;
    char pad38[0x40];
    int id78;
} WordTable;

extern Shape D_003AC630;
extern Volume D_003AC680;
extern Shape D_003AC688;
extern Volume D_003AC6D8;
extern Packet D_0021D000;
extern int D_0021D050;
extern Sound *D_0021D054[1];
extern WordTable D_002AD6C0;
extern void *func_12D068(unsigned int signature);
extern int func_1EEFE8(int a0, unsigned int a1);

static __inline__ void Set3(Vec3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

void func_19AAE8(Obj *o)
{
    unsigned int first;

    o->cls->body = &D_003AC680;
    o->cls->body->count = 2;
    o->cls->body->shape = &D_003AC630;
    D_003AC630.part[0].kind = 5;
    Set3(&D_003AC630.part[0].pos, 0.0f, 1.5f, 0.0f);
    Set3(&D_003AC630.part[0].size, 3.0f, 2.5f, 0.1f);
    D_003AC630.part[1] = D_003AC630.part[0];
    D_003AC630.part[1].pos.z = -1.0f;
    o->cls->beam = &D_003AC6D8;
    D_003AC6D8.count = 2;
    D_003AC6D8.shape = &D_003AC688;
    D_003AC688 = D_003AC630;
    D_0021D054[0] = func_12D068(0x39E21E69);
    if (D_0021D054[0] != 0) {
        D_0021D054[0]->f1C = 8.0f;
        D_0021D054[0]->f18 = 2.0f;
        D_0021D054[0]->f14 = 0.5f;
    }
    first = (D_002AD6C0.id34 << 16) | 0x90003061;
    D_0021D000.first = first;
    D_0021D050 = func_1EEFE8((int)&D_0021D000, (D_002AD6C0.id78 << 16) | 0x880060C1);
}
