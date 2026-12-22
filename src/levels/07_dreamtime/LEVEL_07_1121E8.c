/* RAC5 role
 * Symbol: func_1121E8
 * Name: EmitParticleInRange
 * Kind: descriptive
 * Subsystem: Particles / Emission
 * Confidence: high
 * Behavior: Emits one particle with the given tag, a random position between
 *   the source's two bounds, scale 1, and a direction pair whose first
 *   component is random in -1..1 and whose second is the matching positive
 *   root.
 * Evidence: func_099640 is this module's PAR_Emit. rand is scaled by 1/2^31
 *   for both values. The second component is the square root of one minus the
 *   first one squared.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x1121E8; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x1121E8 */
typedef struct Bounds {
    char pad0[0xC];
    float lo;
    float hi;
} Bounds;

typedef struct Src {
    char pad0[0x30];
    Bounds *bounds;
} Src;

typedef struct Particle {
    int id;
    float pos;
    int tag;
    float s;
    float c;
    float scale;
    char flag;
} Particle;

extern int rand(void);
extern float sqrtf(float x);
extern Particle *func_099640(int *tmp, Src *src, int n);

static __inline__ float RandRange(float lo, float hi)
{
    float range;

    range = hi - lo;
    return lo + range * ((float)rand() * 4.656613e-10f);
}

void func_1121E8(Src *src, int tag)
{
    int tmp = 0;
    Particle *p;
    Bounds *b;
    float c;

    p = func_099640(&tmp, src, 1);
    if (p != 0) {
        b = src->bounds;
        p->id = 0;
        p->scale = 1.0f;
        p->flag = 0;
        p->pos = RandRange(b->lo, b->hi);
        p->tag = tag;
        c = RandRange(-1.0f, 1.0f);
        p->c = c;
        p->s = sqrtf(1.0f - c * c);
    }
}
