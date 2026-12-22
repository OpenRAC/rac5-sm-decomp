/* RAC5 role
 * Symbol: func_014DA0
 * Name: TryMeleeHit
 * Kind: inferred
 * Subsystem: Combat / Melee
 * Confidence: medium
 * Behavior: Notifies every object around a point in front of the attacker
 *   and returns whether the player stands in reach. The point lies half the
 *   reach along the facing of the attacker; each object found there gets its
 *   class callback with kind 2. The result is that of func_014EC0 for the
 *   height limit, the squared reach and the facing limit.
 * Evidence: func_01CD48 collects up to 16 objects around the point, the
 *   facing is read at 0x20 and the position at 0x30. func_014EC0 tests height,
 *   distance and facing toward a reference point, which is taken to be the
 *   player. Two attack updates apply damage when the result is not 0.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x014DA0; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x014DA0 */
typedef struct Hit Hit;

typedef struct {
    char pad0[0x20];
    void (*notify)(Hit *self, int kind, float f, int a, float *pos, int b, int c);
} Vtbl;

struct Hit {
    char pad0[0x40];
    Vtbl *vtbl;
};

typedef struct {
    char pad0[0x20];
    float side[3];
    float pad2C;
    float pos[4];
} Obj;

static inline void Copy4(float *d, float *s)
{
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = s[3];
}

extern int func_01CD48(float h, Hit **out, int max, float *p, int a, int b, int c, int d);
extern int func_014EC0(Obj *o, float a, float b, float c);

int func_014DA0(Obj *o, float a, float b, float c)
{
    Hit *hits[16];
    float p[4];
    int n;
    int i;
    float h;

    h = b * 0.5f;
    Copy4(p, o->pos);
    p[0] = p[0] + o->side[0] * h;
    p[2] = p[2] + o->side[2] * h;
    n = func_01CD48(h, hits, 16, p, 0x69, 1, 0x30, 1);
    for (i = 0; i < n; i++) {
        if (hits[i]->vtbl->notify) {
            hits[i]->vtbl->notify(hits[i], 2, 0.0f, 0, o->pos, 0, 0);
        }
    }
    return func_014EC0(o, a, b * b, c);
}
