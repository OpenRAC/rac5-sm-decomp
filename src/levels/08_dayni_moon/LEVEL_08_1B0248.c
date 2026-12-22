/* RAC5 role
 * Symbol: func_1B0248
 * Name: UpdateFallingMarker
 * Kind: descriptive
 * Subsystem: Actors / Moving hazard
 * Confidence: medium
 * Behavior: Moves the object height toward its owner height plus 4 with a
 *   damped spring, limited in speed, and advances it along z by a fixed step.
 *   When it passes the reference depth it stops both sounds, starts a 60 frame
 *   timer and returns. Until then it queues its draw callback, emits a
 *   particle on alternating sides, acts on the player record when it is close
 *   enough, with an amount read from a table, and applies its direction to
 *   objects of one class found by two sweeps.
 * Evidence: func_088AA8 stops a positional sound, func_088BB8 queues
 *   func_1B31D0 as a callback, and func_040D98 is called when the reference
 *   position in D_002843D0 is close. func_2025D0 checks the class of each
 *   swept object before func_202600 is called on it. The identity of the
 *   object is not known.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1B0248; one complete USA placement
 */

/* LEVEL_08.REL:0x1B0248 */
typedef struct { float x, y, z; } V3;
typedef struct { float x, y, z, w; } V4;
typedef struct {
    V4 pos;
    float f20;
    float f24;
    float f28;
    void *tbl;
} Cfg;
typedef struct { char pad0[0x34]; float f34; } Src;
typedef struct { char pad0[0x38]; float f38; } Ref;
typedef struct { char pad0[0x30]; float f30; char pad34[4]; float f38; } Ref2;
typedef struct {
    char pad0[0x30];
    float x;
    float py;
    float z;
    char pad3C[0x46 - 0x3C];
    unsigned char state;
    char pad47[0x54 - 0x47];
    Src **src;
    char *ctx;
    char pad5C[0x64 - 0x5C];
    unsigned int flags;
    char pad68[0x70 - 0x68];
    float f70;
} Obj;

extern float D_00237E1C;
extern float D_0026F7E0[];
extern float D_0026F7F0[];
extern V3 D_0026F640;
extern unsigned int D_0023CB38;
extern int D_00251BCC;
extern int D_003E7B68;
extern Ref2 D_002843D0;
extern float D_00261B18[];
extern int D_00278508;
extern int D_0027850C;

extern unsigned int func_003480(void);
extern void func_1B31D0(void *argument);
extern void func_088AA8(char *record);
extern int func_088BB8(void *argument, void (*callback)(void *), unsigned int key);
extern void func_110EE0(int a, Cfg *c, int n, float f, float g);
extern int func_0288B8(void);
extern void func_040D98(int first, int second, void *third, int fourth, void *fifth, float amount);
extern int func_01D340(char **out, int n, V4 *a, V3 *b, float g, int c, int d, int e, int f);
extern int func_2025D0(char *object);
extern void func_202600(char *object, float *dir);

void func_1B0248(Obj *o)
{
    int n, k, two;
    float *vel, *pos;
    float t, v, c0, c1, c2;
    float tgt;
    V4 a;
    Cfg cfg;
    V3 w;
    char *arr[16];
    char *e;
    int cnt, nb;
    unsigned i;
    float x;
    Ref *r;
    char *ctx;

    tgt = (*o->src)->f34;
    ctx = o->ctx;
    vel = (float *)(ctx + 0x3B4);
    pos = &o->py;
    c0 = D_0026F7E0[0];
    c1 = D_0026F7E0[1];
    c2 = D_0026F7E0[2];
    k = (int)(D_00237E1C * 59.9988022f);
    two = 2;
    n = *(k >= two ? &two : &k);
    t = tgt + 4.0f;
    if (n > 0) {
        do {
            v = (t - *pos) * c0 - *vel * c1;
            *vel = v;
            if (c2 < v)
                *vel = c2;
            else if (v < -c2)
                *vel = -c2;
            *pos = *pos + *vel;
        } while (--n != 0);
    }
    o->z = o->z + 1.5000001f;
    r = (Ref *)func_003480();
    if (r->f38 <= o->z) {
        o->state = 1;
        func_088AA8(*(char **)(ctx + 0x39C));
        func_088AA8(*(char **)(ctx + 0x19C));
        o->f70 = 60.0f;
        o->flags = o->flags | 0x20;
        return;
    }
    func_088BB8(o, func_1B31D0, 1);
    x = o->x;
    a.x = x - 0.75f;
    a.z = o->z + 10.0f;
    cfg.pos.x = a.x;
    a.y = tgt;
    cfg.pos.y = tgt;
    cfg.pos.z = a.z;
    if (D_0023CB38 & 1)
        cfg.pos.x = x + 0.75f;
    cfg.pos.w = 0;
    cfg.f28 = 1.0f;
    cfg.tbl = &D_003E7B68;
    cfg.f20 = 0.5f;
    cfg.f24 = 0.9f;
    func_110EE0(D_00251BCC, &cfg, 30, cfg.pos.w, cfg.pos.w);
    if (D_002843D0.f38 <= a.z && a.z - 1.5000001f <= D_002843D0.f38) {
        if (__builtin_fabsf(D_002843D0.f30 - o->x) <= 1.0f) {
            x = D_0026F7F0[func_0288B8()];
            func_040D98(1, 2, 0, (int)D_00261B18, o, x);
        }
    }
    w = D_0026F640;
    a.y = a.y + 0.1f;
    cnt = func_01D340(arr, 16, &a, &w, 1.5000001f, -1, D_00278508, D_0027850C, 1);
    a.x = o->x + 0.75f;
    nb = 16 - cnt;
    cnt = cnt + func_01D340(arr + cnt, nb, &a, &w, 1.5000001f, -1, D_00278508, D_0027850C, 1);
    for (i = 0; i < (unsigned)cnt; i++) {
        e = arr[i];
        if (func_2025D0(e))
            func_202600(e, D_00261B18);
    }
}
