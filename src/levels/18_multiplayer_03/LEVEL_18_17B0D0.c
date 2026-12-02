/* LEVEL_18:0x17B0D0 -- placement copy of LEVEL_01_1B0720.c: spawns an oriented table-entry object once the lifetime is long enough, fills its parameter block and registers it with the camera. */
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

typedef struct Cam {
    char pad_00[0x14];
    float f14;
    float f18;
    float f1C;
    float f20;
} Cam;

typedef struct Params {
    int link;
    float dir[3];
    float life;
    float up[3];
    float scale;
    int tag;
} Params;

typedef struct Obj {
    char pad_00[0x58];
    Params *params;
    char pad_5C[0x14];
    float life;
} Obj;

typedef struct Owner {
    char pad_00[0x58];
    int *link;
} Owner;

extern Table *D_001B5D20;
extern float D_001CE2C8[3];

extern Obj *func_06EEF8(Entry *e, int a, float *mat, int b);
extern Cam *func_0211D8(int a);
typedef struct GDE_Sound GDE_Sound;
typedef struct Voice Voice;

extern void func_072BC8(void *owner, GDE_Sound *sound, Voice **handle, int loop,
                        int sound_flags, int positional_flags, unsigned char priority, int active,
                        float volume_ratio, float pitch_ratio, float distance_ratio, float falloff_ratio);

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

static __inline__ void Cross(float *out, float *a, float *b)
{
    out[0] = a[1] * b[2] - a[2] * b[1];
    out[1] = a[2] * b[0] - a[0] * b[2];
    out[2] = a[0] * b[1] - a[1] * b[0];
}

Obj *func_17B0D0(float scale, float life, Owner *owner, float *rot, float *dir, int tag)
{
    float m[16];
    float *mp;
    int key;
    Entry *e;
    Obj *obj;
    Params *p;
    Cam *cam;

    if (life < 30.0f) {
        return 0;
    }
    key = 0x3795CB33;
    mp = m;
    m[8] = dir[0];
    m[9] = dir[1];
    m[10] = dir[2];
    m[4] = D_001CE2C8[0];
    m[5] = D_001CE2C8[1];
    m[6] = D_001CE2C8[2];
    Cross(mp, D_001CE2C8, dir);
    m[12] = rot[0];
    m[13] = rot[1];
    m[14] = rot[2];
    m[15] = rot[3];
    m[3] = 0.0f;
    m[7] = 0.0f;
    m[11] = 0.0f;
    e = FindEntry(D_001B5D20, key);
    if (e == 0) {
        obj = 0;
    } else {
        obj = func_06EEF8(e, 0, mp, 0xFF);
    }
    if (obj == 0) {
        return 0;
    }
    obj->life = life;
    p = obj->params;
    Copy3(p->dir, dir);
    Copy3(p->up, &m[4]);
    p->life = life;
    p->scale = scale;
    p->link = *owner->link;
    p->tag = tag;
    cam = func_0211D8(0);
    if (cam != 0) {
        func_072BC8(obj, (GDE_Sound *)cam, 0, 0, 0, 0, 0, 1,
                    cam->f14, cam->f18, cam->f1C, cam->f20);
    }
    return obj;
}
