/* RAC5 role
 * Symbol: func_18C090
 * Name: SetSideFlagsForPoint
 * Kind: inferred
 * Subsystem: Object update / Side test
 * Confidence: medium
 * Behavior: Fetches a global point and stops when it is outside the optional
 *   volume. Chooses one of two five-byte lists by the sign of a dot product
 *   and passes every used id to the flag setter.
 * Evidence: func_084588 is a point-in-volume test. func_0180C0 sets one bit
 *   in one global word and clears it in another. The dot product uses the
 *   object's position at +0x30 rather than an axis, so the intended side test
 *   needs confirmation.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x18C090; one complete USA placement
 */

/* LEVEL_03.REL:0x18C090 */
typedef struct Info {
    char pad0[8];
    void *target;
    char pad0C[0x1A];
    unsigned char front[5];
    unsigned char back[5];
} Info;

typedef struct Obj {
    char pad0[0x30];
    float pos[3];
    char pad3C[0x18];
    Info *info;
} Obj;

typedef struct Vecs {
    float v[4];
    float d[3];
} Vecs;

static __inline__ void Sub3(float *r, float *a, float *b)
{
    r[0] = a[0] - b[0];
    r[1] = a[1] - b[1];
    r[2] = a[2] - b[2];
}

static __inline__ float Dot3(float *a, float *b)
{
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

extern void func_01A0B0(float *out);
extern int func_084588(void *target, float *dir);
extern void func_0180C0(int id, int arg);

void func_18C090(Obj *o)
{
    Vecs t;
    Info *info;
    unsigned char *s;
    unsigned char *arr;
    unsigned char *end;

    info = o->info;
    func_01A0B0(t.v);
    Sub3(t.d, t.v, o->pos);
    if (info->target != 0) {
        if (func_084588(info->target, t.v) == 0) {
            return;
        }
    }
    if (Dot3(t.d, o->pos) < 0.0f) {
        arr = info->back;
    } else {
        arr = info->front;
    }
    s = arr;
    end = s + 5;
    do {
        if (*s != 0xFF) {
            func_0180C0(*s, 0);
        }
        s++;
    } while (s < end);
}
