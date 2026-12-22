/* RAC5 role
 * Symbol: func_0D2E20
 * Name: EmitTimedParticle
 * Kind: descriptive
 * Subsystem: Particles / Emission
 * Confidence: medium
 * Behavior: Emits one particle into the given particle table entry. When a
 *   record is available, clears its 0x6C bytes and stores the colour, its
 *   alpha in a field of its own, a duration with its progress step per 1/30
 *   second, and the remaining parameters. Copies the position when one is
 *   given and otherwise sets a byte that marks it as missing.
 * Evidence: func_08CFE0 is this module's PAR_Emit, which takes an entry
 *   number and a record count. The step is 0.033333335 divided by the
 *   duration, and the duration is stored in two fields. The code that updates
 *   the record and the meaning of the other parameters are not known.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x0D2E20; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x0D2E20 */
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
extern Rec *func_08CFE0(int *out, void *owner, int n);

void func_0D2E20(void *owner, float *pos, unsigned int color, int e, float f18, float b, int h, float a, int j)
{
    int ok;
    Rec *r;
    Sub *p;

    r = func_08CFE0(&ok, owner, 1);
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
