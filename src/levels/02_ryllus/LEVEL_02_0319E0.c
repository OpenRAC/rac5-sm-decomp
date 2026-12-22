/* RAC5 role
 * Symbol: func_0319E0
 * Name: CheckPointInView
 * Kind: descriptive
 * Subsystem: Actors / Targeting
 * Confidence: medium
 * Behavior: Builds the flat direction and distance from an actor to a point
 *   and compares the direction with the actor's forward vector. With an object
 *   given, it reads the state of one of its entries and returns 0 when that
 *   state is below 2 or the point is not ahead; without one it copies the
 *   point's flat position to the output. It returns 2 when the point is in
 *   range and ahead, and otherwise 1 when the entry state is not 2, else 0.
 * Evidence: The comparison uses the dot product with a cosine limit and a
 *   range argument, and func_180CC8 and func_167B30 return the entry state.
 *   The names of the entry states are still unknown.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x0319E0; 9 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x0319E0 */
typedef struct {
    char pad0[0x30];
    float x;
    char pad34[4];
    float z;
} Src_t;

typedef struct {
    Src_t *src;
    float *pos;
    char pad8[0x10];
    unsigned char flags;
    char pad19[3];
} Ent_t;

typedef struct {
    char pad0[0x58];
    Ent_t *ents;
} Obj_t;

typedef struct {
    char pad00[0x20];
    float x20;
    char pad24[4];
    float x28;
    char pad2C[4];
    float x30;
    char pad34[4];
    float x38;
} Actor;

extern float sqrtf(float x);
extern int func_180CC8(Obj_t *o, int i);
extern int func_167B30(void *, int);

unsigned char func_0319E0(float cosmin, float range, float *out, Actor *a, Obj_t *o, unsigned char idx, int mode, float *p)
{
    float d[2];
    float len;
    float inv;
    int ahead;
    unsigned int st;

    d[0] = p[0] - a->x30;
    d[1] = p[2] - a->x38;
    len = sqrtf(d[0] * d[0] + d[1] * d[1]);
    inv = 1.0f / len;
    d[0] = d[0] * inv;
    d[1] = d[1] * inv;
    ahead = d[0] * a->x20 + d[1] * a->x28 >= cosmin;
    st = 2;
    if (o != 0) {
        if (mode == 0) {
            st = func_180CC8(o, idx);
        } else {
            st = ((int (*)())func_167B30)(o, idx);
        }
        if (st < 2) {
            return 0;
        }
        if (!ahead) {
            return 0;
        }
    } else {
        out[0] = p[0];
        out[1] = p[2];
    }
    if (len <= range && ahead) {
        return 2;
    }
    return st != 2;
}
