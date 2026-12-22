/* RAC5 role
 * Symbol: func_18E990
 * Name: SetStreetLightState
 * Kind: descriptive
 * Subsystem: Objects / Level10StreetLight
 * Confidence: high
 * Behavior: Enters a state of the street light and stores the state byte.
 *   State 2 resets a scale vector and a factor to 1 and saves the object
 *   matrix; state 3 picks a start phase of 0 or pi at random, saves the matrix
 *   and sets a 30 frame timer; state 4 builds a rotation matrix from the
 *   cosine of the phase and starts a sound; state 5 plays another sound,
 *   starts the emitters of func_18EE18, sets a timer of 7.5 and an object
 *   flag. Other states only change the byte.
 * Evidence: All callers lie in the update code of the original class
 *   Level10StreetLight. func_122178 builds a rotation matrix and func_081000
 *   starts a positional sound from the records at D_003A02C8 and D_003A02CC.
 *   The state names are not known.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x18E990; one complete USA placement
 */

/* LEVEL_10.REL:0x18E990 */
typedef struct {
    float m[16];
    float turn[16];
    float v80[3];
    float f8C;
    float f90;
    float f94;
    float f98;
    int w9C;
} Aux;

typedef struct {
    float m[16];
    char pad40[5];
    unsigned char state;
    char pad46[0x12];
    Aux *aux;
    char pad5C[8];
    unsigned int flags;
    char pad68[8];
    float f70;
} Obj;

typedef struct {
    char pad0[0x14];
    float f14, f18, f1C, f20;
} Rec;

typedef struct {
    Rec *rec;
} Glob;

extern float D_0022C6E8[3];
extern Glob D_003A02C8;
extern Glob D_003A02CC;
extern int rand(void);
extern float cosf(float x);
extern void func_122178(float *v, float s);
extern void func_081000(Obj *o, Rec *r, int a, int b, int c, int d, int e, int f, float x, float y, float z, float w);
extern void func_18EE18(Obj *o);

static __inline__ float Random(float range)
{
    return (float)rand() * 4.656612873077393e-10f * range;
}

static __inline__ void Copy3(float *d, const float *s)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
}

static __inline__ void CopyMatrix(float *d, const float *s)
{
    d[8] = s[8];
    d[9] = s[9];
    d[10] = s[10];
    d[11] = s[11];
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = s[3];
    d[4] = s[4];
    d[5] = s[5];
    d[6] = s[6];
    d[7] = s[7];
    d[12] = s[12];
    d[13] = s[13];
    d[14] = s[14];
    d[15] = s[15];
}

void func_18E990(Obj *o, unsigned char st)
{
    Aux *aux = o->aux;
    Rec *r;
    float angle;

    switch (st) {
    case 2:
        aux->f98 = 1.0f;
        Copy3(aux->v80, D_0022C6E8);
        CopyMatrix(aux->m, o->m);
        break;
    case 3:
        if (Random(100.0f) < 50.0f)
            aux->f94 = 0;
        else
            aux->f94 = 3.1415927410125732f;
        CopyMatrix(aux->m, o->m);
        o->f70 = 30.0f;
        break;
    case 4:
        angle = cosf(aux->f94) * aux->f8C * aux->f90;
        func_122178(aux->turn, angle);
        aux->w9C = 0;
        r = D_003A02C8.rec;
        if (r)
            func_081000(o, r, 0, 0, 0, 0, 0, 1, r->f14, r->f18, r->f1C, r->f20);
        break;
    case 5:
        r = D_003A02CC.rec;
        if (r)
            func_081000(o, r, 0, 0, 0, 0, 0, 1, r->f14, r->f18, r->f1C, r->f20);
        func_18EE18(o);
        o->f70 = 7.5f;
        o->flags |= 0x20;
        break;
    }
    o->state = st;
}
