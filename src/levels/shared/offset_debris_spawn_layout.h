typedef struct {
    float x;
    float y;
    float z;
    float w;
} Vec4;

typedef struct {
    char pad_00[0x24];
    int id_24;
    char pad_28[0x1C];
} Entry;

typedef struct {
    char pad_00[0x34];
    Entry *list_34;
    unsigned int count_38;
} Mgr;

typedef struct {
    char pad_00[0x24];
    int w_24;
} Body;

typedef struct {
    char pad_00[0x30];
    Vec4 pos_30;
    char pad_40[0x18];
    Body *body_58;
} Obj;

extern Mgr *D_00206D90;
extern float D_00229268[];
extern int D_00229278[];
extern char D_002292A0[];
extern int D_002292B8[];
extern int rand(void);
extern float cosf(float x);
extern float sinf(float x);
extern float sqrtf(float x);
extern void func_125E78(float *out, float *m, float *src);
extern void func_0EF930(int a, float *v);
extern Obj *func_07C558(void *def, unsigned int key, int a, int b);
extern float func_07CEB0(void *self, void *dst, int key);
extern void func_125128(void *a, void *b, void *c);
extern void func_1CFC20(Obj *o, void *w58, char *tab, void *buf, int m);

static __inline__ Entry *Find(int id)
{
    unsigned int i;

    for (i = 0; i < D_00206D90->count_38; i++) {
        if (D_00206D90->list_34[i].id_24 == id) {
            return &D_00206D90->list_34[i];
        }
    }
    return 0;
}

static __inline__ float RandRange(float base, float range)
{
    return (float)rand() * 4.656612873077393e-10f * range + base;
}

static __inline__ Obj *Spawn(unsigned int key)
{
    Entry *e;

    e = Find(0x3C9FA831);
    if (e == 0) {
        return 0;
    }
    return func_07C558(e, key, 0, 0xFF);
}

static __inline__ void SetLen2(Vec4 *v, float len)
{
    float d;

    d = v->x * v->x + v->z * v->z;
    if (d < 2.384185791015625e-07f) {
        return;
    }
    d = len / sqrtf(d);
    v->x = d * v->x;
    v->z = d * v->z;
}
