/* RAC5 role
 * Symbol: func_1A2370
 * Name: InitParticleSlots
 * Kind: descriptive
 * Subsystem: Particles / Emission
 * Confidence: medium
 * Behavior: Fills two arrays of particle slots from a spawn description.
 *   Each slot of the first array gets two random unit directions and a random
 *   fraction of the scale of its source record. Each slot of the second array
 *   gets one random unit direction and two random numbers from 0 to 1.
 * Evidence: func_117C80 writes the cosine and sine of a random angle. The
 *   two counts come from offsets 0x08 and 0x10 of the description and the
 *   0x80-byte source records from offset 0x04.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x1A2370; 7 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x1A2370 */
typedef struct Src {
    char pad_00[0x28];
    float scale;
    char pad_2C[0x80 - 0x2C];
} Src;

typedef struct Cfg {
    char pad_00[4];
    Src *srcs;
    int countA;
    char pad_0C[4];
    int countB;
} Cfg;

typedef struct Vec2 {
    float x;
    float y;
} Vec2;

typedef struct SlotA {
    Vec2 first;
    Vec2 second;
    float v;
} SlotA;

typedef struct SlotB {
    Vec2 direction;
    float a;
    float b;
} SlotB;

extern int rand(void);
extern void func_117C80(Vec2 *direction);

static __inline__ void RandomDirections(Vec2 *first, Vec2 *second)
{
    func_117C80(first);
    func_117C80(second);
}

void func_1A2370(SlotA *a, SlotB *b, Cfg *cfg)
{
    int i;
    int j;
    int n;
    int m;
    Src *s;
    float scale;

    n = cfg->countA;
    for (i = 0; i != n; i++) {
        s = &cfg->srcs[i];
        RandomDirections(&a[i].first, &a[i].second);
        scale = s->scale;
        a[i].v = scale * ((float)rand() * 4.656612873077393e-10f);
    }
    m = cfg->countB;
    for (j = 0; j != m; j++) {
        func_117C80(&b[j].direction);
        b[j].a = (float)rand() * 4.6566123179658803e-10f;
        b[j].b = (float)rand() * 4.6566123179658803e-10f;
    }
}
