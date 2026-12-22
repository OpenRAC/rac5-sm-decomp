/* RAC5 role
 * Symbol: func_134E88
 * Name: SpawnOrientedProjectile
 * Kind: inferred
 * Subsystem: Objects / Spawn
 * Confidence: medium
 * Behavior: Builds a matrix from a direction, the reference axis D_001CCD48
 *   and a position, looks up class 0x74D239BE in the object table D_001B48A0
 *   and creates an object from it. On success it stores the life time, the tag
 *   and the direction in the object's parameter block, copies the position,
 *   clears two fields and returns the object; it returns 0 when the class is
 *   missing or the creation fails.
 * Evidence: func_06F830 creates an object from a table entry, a class key
 *   and a matrix, as in the other spawn functions of the level. The class name
 *   behind the key and the meaning of the tag are still unknown.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x134E88; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x134E88 */
typedef struct Entry {
    char pad_00[0x24];
    int hash;
    char pad_28[0x1C];
} Entry;

typedef struct Table {
    char pad_00[0x34];
    Entry *entries;
    unsigned int count;
} Table;

typedef struct Params {
    float dir[3];
    float life;
    char pad_10[0x10];
    int tag;
} Params;

typedef struct Obj {
    char pad_00[0x30];
    float pose[4];
    char pad_40[5];
    unsigned char b45;
    char pad_46[0x58 - 0x46];
    Params *params;
    char pad_5C[0x14];
    int w70;
} Obj;

extern Table *D_001B48A0;
extern float D_001CCD48[3];

extern Obj *func_06F830(Entry *e, int a, float *mat, int b);

static __inline__ Entry *FindEntry(Table *t, int hash)
{
    unsigned int i;

    for (i = 0; i < t->count; i++) {
        if (t->entries[i].hash == hash) {
            return &t->entries[i];
        }
    }
    return 0;
}

static __inline__ void Copy3(float *dst, float *src)
{
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
}

static __inline__ void Copy4(float *dst, float *src)
{
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
}

static __inline__ void Cross(float *out, float *a, float *b)
{
    out[0] = a[1] * b[2] - a[2] * b[1];
    out[1] = a[2] * b[0] - a[0] * b[2];
    out[2] = a[0] * b[1] - a[1] * b[0];
}

Obj *func_134E88(void *unused, float *rot, float *dir, int tag, float life)
{
    float m[16];
    float *mp;
    int key;
    Obj *obj;
    Params *p;
    Entry *entry;

    key = 0x74D239BE;
    mp = m;
    m[8] = dir[0];
    m[9] = dir[1];
    m[10] = dir[2];
    m[4] = D_001CCD48[0];
    m[5] = D_001CCD48[1];
    m[6] = D_001CCD48[2];
    Cross(mp, D_001CCD48, dir);
    m[12] = rot[0];
    m[13] = rot[1];
    m[14] = rot[2];
    m[15] = rot[3];
    m[3] = 0.0f;
    m[7] = 0.0f;
    m[11] = 0.0f;
    entry = FindEntry(D_001B48A0, key);
    if (entry == 0) {
        obj = 0;
    } else {
        obj = func_06F830(entry, key, mp, 0xFF);
    }
    if (obj != 0) {
        p = obj->params;
        obj->w70 = 0;
        p->life = life;
        p->tag = tag;
        Copy3(p->dir, dir);
        Copy4(obj->pose, rot);
        obj->b45 = 0;
    }
    return obj;
}
