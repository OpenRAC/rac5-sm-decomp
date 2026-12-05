struct Obj;
typedef struct Obj Obj;
typedef struct Object Object;
typedef struct Actor Actor;

typedef struct V4 {
    float x, y, z, w;
} V4;

typedef struct Part {
    char pad0[0x30];
    V4 pos;
} Part;

typedef struct Hi {
    unsigned char b0 : 1;
    unsigned int rest : 31;
} Hi;

typedef union Flags {
    unsigned long long all;
    struct {
        unsigned int lo;
        Hi hi;
    } w;
} Flags;

typedef union Flags2 {
    unsigned long long all;
    struct {
        unsigned int lo;
        float f96C;
    } w;
} Flags2;

typedef struct Player {
    char pad0[0x30];
    V4 pos;
    char pad40[0x100 - 0x40];
    short state;
    short next;
    short prev;
    char pad106[0x2C0 - 0x106];
    float t2C0;
    char pad2C4[0x59C - 0x2C4];
    Part *link;
    char pad5A0[0x960 - 0x5A0];
    Flags flags;
    Flags2 flags2;
    char pad970[0x984 - 0x970];
    unsigned int cnt984;
    char pad988[0x994 - 0x988];
    float f994;
    char pad998[0xAA0 - 0x998];
    float tAA0;
    char padAA4[0xFC0 - 0xAA4];
    float fFC0;
    float fFC4;
    char padFC8[0xFCC - 0xFC8];
    unsigned char bFCC;
} Player;

extern void func_037D78(void *obj);
extern void func_039F40(Player *p);
extern void func_0470D0(Player *p);
extern void func_04F640(char *record);
extern int func_054990(Object *object);
extern void func_03AF30(Player *p);
extern int func_03B1F8(Player *p);
extern void func_03A330(Player *p);
extern unsigned int func_079388(void);
extern void func_079328(unsigned int value);
extern void func_038420(Player *p);
extern void func_038690(Player *p);
extern void func_03A8A0(struct Obj *o, float d);
extern void func_03A998(Actor *a);
extern void func_048718(Player *p);
extern void func_048DB8(Player *p);
extern void func_0497B8(struct Obj *o);
extern int func_0383A8(char *object);
extern void func_0037D8(void);
extern int func_026EC0(int a0, int a1);
extern long long func_026F18(int a0);
extern void func_104890(float *dst, float *src);
extern void func_026FA0(int a, int b, float f, float *c);
extern void func_026D98(Obj *o, float *acc, float dt);
extern void func_05DB30(Player *p, int a1);

static __inline__ void V4Copy(V4 *d, V4 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
    d->w = s->w;
}

static __inline__ float Clamp(float v, float lo, float hi)
{
    float *r;
    float *rv = &v;
    float *rl = &lo;
    float *rh = &hi;

    if (v < lo)
        r = rl;
    else if (hi < v)
        r = rh;
    else
        r = rv;
    return *r;
}
