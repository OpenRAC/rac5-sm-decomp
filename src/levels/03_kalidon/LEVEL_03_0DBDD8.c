/* RAC5 role
 * Symbol: func_0DBFF0
 * Name: StartScreenEffect
 * Kind: inferred
 * Subsystem: Particles / Viewer effects
 * Confidence: medium
 * Behavior: Reserves one record of an effect and, when one is available,
 *   clears it and fills it: the optional position, the color with its alpha
 *   byte stored apart, three float settings, a mode, a mask and a flag byte.
 *   Without a position a flag of the record is set instead. The sixth float
 *   field is 1/30 divided by the duration.
 * Evidence: func_0973B0 returns the record and reports success through its
 *   first argument, and memset clears 0x6C bytes. LEVEL_01:0x0DC120 finds the
 *   effect of a viewer and passes its request on to this function. What the
 *   mode and the mask select is not established.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x0DBDD8; 20 complete USA placements
 *   share this behavior
 */

/* USA LEVEL_03.REL copy of the LEVEL_01.REL source src/levels/01_pokitaru/LEVEL_01_0DBFF0.c
   (LEVEL_01.REL 0x0DBFF0, matched in PR #476), placed at 0x0DBDD8. Calls and data
   use this module's local addresses. */
typedef struct {
    float a;
    float b;
    float c;
    int d;
    int e;
    int f;
    float g;
    int h;
    unsigned char i;
    unsigned char j;
    char pad22[2];
} Sub;

typedef struct {
    char pad00[8];
    int w08;
    float pos[3];
    float f18;
    char pad1C[4];
    float f20;
    Sub sub;
    char pad48[0x24];
} Rec;

extern void *memset(void *p, int c, unsigned int n);
extern Rec *func_0973B0(int *out, void *owner, int n);

void func_0DBFF0(void *owner, float *pos, float f18, unsigned int color, float b, float a, int e, int h, int j)
{
    int ok;
    Rec *r;
    Sub *p;

    r = func_0973B0(&ok, owner, 1);
    if (ok != 0) {
        memset(r, 0, 0x6C);
        p = &r->sub;
        r->f18 = f18;
        r->f20 = 1.0f;
        r->w08 = color;
        if (pos != 0) {
            r->pos[0] = pos[0];
            r->pos[1] = pos[1];
            r->pos[2] = pos[2];
            p->i = 0;
        } else {
            p->i = 1;
        }
        p->h = h;
        p->j = j;
        p->d = color >> 24;
        p->c = b;
        p->e = e;
        p->b = a;
        p->a = a;
        p->f = 0;
        p->g = 0.033333335f / a;
    }
}
