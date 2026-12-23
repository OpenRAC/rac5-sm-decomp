/* RAC5 role
 * Symbol: func_128238
 * Name: EmitPathParticle
 * Kind: descriptive
 * Subsystem: Effects / Particle emitter
 * Confidence: medium
 * Behavior: Creates one particle through func_08E298 with an effect record
 *   chosen at random from the emitter's list and stores the given life time
 *   and the emitter in it. The sideways offset is random within the spread, or
 *   a random lane when the emitter has two or more lanes; a second random
 *   offset and eight random bytes below 255 follow. The particle starts at the
 *   first point of the emitter path, is stepped once by func_1284A0, and 1 is
 *   returned; 0 means no particle was available.
 * Evidence: The effect table D_001666AC has 0xCC-byte records. func_1284A0
 *   interpolates the point list of the same source object and builds a matrix
 *   in the scratch buffer. The use of the eight random bytes is not
 *   established.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x128238; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x128238 */
typedef unsigned char u8;

typedef struct {
    char pad0[0x1C];
    u8 kinds[0x10];
    int count;
} Info;

typedef struct {
    int pad;
    float *vec;
} VecSrc;

typedef struct {
    VecSrc *src;
    float x;
    char pad8[6];
    u8 modes;
    char padf;
    float spread;
    float spread2;
} Emitter;

typedef struct {
    void *owner;
    float y;
    float a;
    float b;
    float life;
    u8 c[8];
    float pos[3];
} Part;

typedef struct {
    char pad[0x54];
    Emitter *emit;
    Info *info;
} Obj;

extern int rand(void);
extern char *D_001666AC;
extern Part *func_08E298(int *, char *, int);
extern float func_1284A0(Part *, void *, int);

static __inline__ int RandIndex(int n)
{
    return n ? rand() % n : 0;
}

static __inline__ float RandUnit(void)
{
    return rand() * 4.656612873077393e-10f;
}

static __inline__ float RandRange(float lo, float hi)
{
    float range = hi - lo;

    return lo + range * RandUnit();
}

static __inline__ void CopyVec(float *d, float *s)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
}

int func_128238(Obj *obj, float life)
{
    char scratch[0x30];
    int one;
    Info *info = obj->info;
    Emitter *em = obj->emit;
    Part *p;

    one = 1;
    do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 5 of 154 words differ */
        char *effect = D_001666AC + info->kinds[RandIndex(info->count)] * 0xCC;

        p = func_08E298(&one, effect, 1);
    } while (0);
    if (p != 0) {
        p->life = life;
        p->owner = obj;
        if (em->modes < 2 || em->spread == 0.0f) {
            p->a = RandRange(-em->spread, em->spread);
        } else {
            int n = RandIndex(em->modes);
            float w = em->spread;
            float step = (w + w) / w;

            p->a = n * step - w;
        }
        p->y = em->x;
        p->b = RandRange(-em->spread2, em->spread2);
        p->c[0] = rand() % 0xFF;
        p->c[1] = rand() % 0xFF;
        p->c[2] = rand() % 0xFF;
        p->c[3] = rand() % 0xFF;
        p->c[4] = rand() % 0xFF;
        p->c[5] = rand() % 0xFF;
        p->c[6] = rand() % 0xFF;
        p->c[7] = rand() % 0xFF;
        CopyVec(p->pos, em->src->vec);
        func_1284A0(p, scratch, 1);
        return 1;
    }
    return 0;
}
