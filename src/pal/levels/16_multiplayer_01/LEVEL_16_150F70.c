/* RAC5 role
 * Symbol: func_150F70
 * Name: DropTeamFlag
 * Kind: inferred
 * Subsystem: Multiplayer
 * Confidence: medium
 * Behavior: Gives the flag a horizontal velocity from the carrier scaled by 25, or uses
 *   default axes without a carrier. Shows both players message 0x18D9 for 75 frames and
 *   clears the link.
 * Evidence: func_150C98 supplies the linked player and func_1172B8 counts the event. The
 *   FlagCTF code and team label suggest a dropped flag.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x152268
 */
typedef struct {
    int w0;
    char *s4;
    float v[3];
    float c[3];
    int w20;
} Node;
typedef struct {
    char pad0[0x45];
    unsigned char state;
    char pad1[0x58 - 0x46];
    Node *node;
    char pad2[0x70 - 0x5C];
    int w70;
} Obj;
typedef struct {
    char pad0[0x298];
    float dir[3];
} Src;

extern float D_001CCD48[3];
extern float D_001CCD38[3];
extern char D_002E5150[];

static inline void Scale3(float *d, float *s, float k)
{
    d[0] = s[0] * k;
    d[1] = s[1] * k;
    d[2] = s[2] * k;
}

static inline void Cross3(float *o, float *a, float *b)
{
    o[0] = a[1] * b[2] - a[2] * b[1];
    o[1] = a[2] * b[0] - a[0] * b[2];
    o[2] = a[0] * b[1] - a[1] * b[0];
}

static inline void Copy3(float *d, float *s)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
}

extern float sqrtf(float x);
extern void func_038200(Src *s);
extern void func_1172B8(Src *s);
extern char *func_10F330(int id);
extern char *func_115380(char *p);
extern int sprintf(char *buf, const char *fmt, ...);
extern void func_0A7FD0(int i, char *buf, int z, int n);

void func_150F70(Obj *o, Src *src)
{
    Node *n;
    float *c;
    float len2;
    float inv;
    char *fmt;
    int i;

    n = o->node;
    n->w20 = 0;
    o->w70 = 0;
    if (src != 0) {
        c = n->c;
        Scale3(n->v, src->dir, 25.0f);
        n->v[1] = 0.0f;
        Cross3(c, D_001CCD48, n->v);
        len2 = c[0] * c[0] + c[1] * c[1] + c[2] * c[2];
        if (!(len2 < 2.384185791015625e-07f)) {
            inv = 1.0f / sqrtf(len2);
            c[0] = c[0] * inv;
            c[1] = c[1] * inv;
            c[2] = c[2] * inv;
        }
        func_038200(src);
        func_1172B8(src);
    } else {
        Copy3(n->v, D_001CCD38);
        Copy3(n->c, D_001CCD48);
    }
    fmt = func_10F330(0x18D9);
    sprintf(D_002E5150, fmt, func_115380(n->s4));
    for (i = 0; i < 2; i++)
        func_0A7FD0(i, D_002E5150, 0, 0x4B);
    o->state = 3;
    n->w0 = 0;
}
