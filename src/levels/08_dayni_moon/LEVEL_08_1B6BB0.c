/* RAC5 role
 * Symbol: func_1B6BB0
 * Name: LandFallingObject
 * Kind: descriptive
 * Subsystem: Effects / Impact
 * Confidence: medium
 * Behavior: Ends the fall of an object. It sets the object's height to the
 *   ground value, starts two effects at that position, plays a sound with the
 *   four stored parameters when the sound exists, calls the spawn helper three
 *   times for the position, and releases the object, dropping its active count
 *   when either end flag is set.
 * Evidence: LEVEL_08 0x1B6478 computes the height as D_0026F55C plus 60
 *   times the remaining time and calls this function when the time runs out.
 *   func_0845F8 tears down the object, func_084758 decrements the counter, and
 *   func_1B72D0 starts by calling rand; what it spawns is not established.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1B6BB0; one complete USA placement
 */

/* LEVEL_08.REL:0x1B6BB0 */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 pos;
    float f0C;
    float f10;
    float f14;
    float f18;
    void *f1C;
} Splash;

typedef struct {
    Vec3 pos;
    float f0C;
    float f10;
    float f14;
    void *f18;
    float f1C;
    float f20;
    float f24;
    void *f28;
} Ring;

typedef struct {
    char pad_00[0x14];
    float f14;
    float f18;
    float f1C;
    float f20;
} Sound;

typedef struct {
    char pad_00[0x30];
    Vec3 pos;
    char pad_3C[0x64 - 0x3C];
    unsigned int flags;
} Obj;

extern float D_0026F55C;
extern void *D_00251DCC;
extern void *D_00251DD0;
extern Sound *D_00251DD4;
extern char D_003E7FB8[];
extern char D_00270348[];
extern char D_00270388[];

extern void func_110EE0(void *mgr, Splash *info, int count, float a, float b);
extern void func_10F5E0(void *mgr, Ring *info, int count, float a, float b);
extern void func_088940(Obj *o, Sound *s, int c, int d, int e, int f, int g, int h, float f0, float f1, float f2, float f3);
extern void func_1B72D0(Vec3 *p);
extern void func_0845F8(void *o, int v);
extern void func_084758(char *o);

static __inline__ void Copy3(Vec3 *d, Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

void func_1B6BB0(Obj *o)
{
    Splash splash;
    Ring ring;
    Sound *s;
    unsigned int i;

    o->pos.y = D_0026F55C;
    Copy3(&splash.pos, &o->pos);
    splash.f0C = 0.0f;
    splash.f1C = D_003E7FB8;
    splash.f10 = 0.3f;
    splash.f14 = 0.0f;
    splash.f18 = 1.0f;
    func_110EE0(D_00251DCC, &splash, 0x50, 0.0f, 0.0f);
    Copy3(&ring.pos, &o->pos);
    ring.pos.y += 0.0f;
    ring.f28 = D_00270388;
    ring.f24 = o->pos.y;
    ring.f20 = 1.0f;
    ring.f18 = D_00270348;
    ring.f1C = 0.0f;
    ring.f0C = 0.0f;
    ring.f10 = 0.0f;
    ring.f14 = 0.0f;
    func_10F5E0(D_00251DD0, &ring, 0x14, 0.0f, 0.0f);
    s = D_00251DD4;
    if (s != 0)
        func_088940(o, s, 0, 0, 0, 0, 1, 1, s->f14, s->f18, s->f1C, s->f20);
    for (i = 0; i < 3; i++)
        func_1B72D0(&o->pos);
    func_0845F8(o, 1);
    if (o->flags & 6)
        func_084758((char *)o);
}
