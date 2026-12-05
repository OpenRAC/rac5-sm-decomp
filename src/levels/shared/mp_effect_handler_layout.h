typedef struct EffectObject EffectObject;

typedef struct V3 {
    float x, y, z;
} V3;

typedef struct Owner {
    char pad0[0x10];
    V3 vel;
    char pad1C[0x100 - 0x1C];
    short s100;
    char pad102[0x36C - 0x102];
    int w36C;
    char pad370[0x59C - 0x370];
    EffectObject *h59C;
    char pad5A0[0x5D0 - 0x5A0];
    int w5D0;
    char pad5D4[0x960 - 0x5D4];
    unsigned long long flags;
} Owner;

typedef struct St {
    Owner *own;
    char sub[0x80];
    float f84;
    char pad88[0xDC - 0x88];
    float fDC;
} St;

typedef struct Obj {
    char pad0[0x30];
    V3 pos;
    char pad3C[0x46 - 0x3C];
    unsigned char state;
    char pad47[0x58 - 0x47];
    St *st;
} Obj;

typedef struct Probe {
    int w[5];
    int hit;
    int w6[2];
} Probe;

extern V3 EFFECT_LAST_POSITION;
extern unsigned int EFFECT_FRAME_COUNTER;
extern char EFFECT_TEMPLATE[];

extern float READ_EFFECT_WEIGHT(void *a0);
extern void PREPARE_EFFECT(void *sub, Obj *o, void *h, void *p);
extern void SET_EFFECT_COLOR(Obj *o, int color);
extern int STEP_EFFECT(void *sub, Obj *o, void *h, void *tbl);
extern void UPDATE_EFFECT_BLEND(EffectObject *h, unsigned int index, float a, int b, int c, float d);
extern void RECORD_EFFECT_POSITION(float *src, int flag);
extern int QUERY_EFFECT_PATH(float s, float *len, Probe *pr, float *a, float *b, int c, int d, int e);
extern void QUEUE_EFFECT_PROBE(int position, int probe, int selector);
extern void SET_OWNER_EFFECT_ENABLED(char *object, unsigned int enabled);
extern void FINISH_EFFECT(char *o);
extern void RESET_EFFECT(void *sub);

static __inline__ void MulAdd(float *d, float *p, float *v, float s)
{
    d[0] = p[0] + v[0] * s;
    d[1] = p[1] + v[1] * s;
    d[2] = p[2] + v[2] * s;
}

static __inline__ void Neg(float *d, float *s)
{
    d[0] = -s[0];
    d[1] = -s[1];
    d[2] = -s[2];
}
