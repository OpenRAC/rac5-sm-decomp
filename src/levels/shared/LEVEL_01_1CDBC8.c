/* RAC5 role
 * Symbol: func_1CDBC8
 * Name: InitRandomOutwardVelocity
 * Kind: descriptive
 * Subsystem: Particles / Motion
 * Confidence: high
 * Behavior: Fills a motion record with a horizontal unit direction scaled by
 *   a random factor between 0.7 and 1.3. The direction is copied from an
 *   explicit vector, or taken from the difference of two positions, or from
 *   the negated facing of the object; the vertical speed, two cleared fields
 *   and the negative reciprocal of the speed are also written.
 * Evidence: The code normalizes the X and Z components with sqrtf, draws one
 *   value with rand and multiplies both speed parameters by it. The use of the
 *   last three output fields by the caller is not confirmed.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x1CDBC8, LEVEL_02.REL + 0x1E2D58,
 *   LEVEL_03.REL + 0x1DE858 and 10 more placements of this source; 13 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x1CDBC8 */
typedef struct {
    char pad[0x20];
    float dx;
    float pad24;
    float dz;
    float pad2c;
    float pos[3];
} Obj;

extern float sqrtf(float x);
extern int rand(void);

static __inline__ void Sub3(float *dst, float *a, float *b)
{
    dst[0] = a[0] - b[0];
    dst[1] = a[1] - b[1];
    dst[2] = a[2] - b[2];
}

static __inline__ float RandRange(float lo, float hi)
{
    float range = hi - lo;

    return lo + range * ((float)rand() * (1.0f / 2147483648.0f));
}

void func_1CDBC8(float speed, float spread, float *out, Obj *obj, float *from, float *dir, Obj *other)
{
    float len;
    float k;
    float f;
    float root;
    float one = 1.0f;

    if (dir != 0) {
        out[0] = dir[0];
        out[1] = dir[1];
        out[2] = dir[2];
        out[3] = dir[3];
    } else {
        if (from != 0) {
            Sub3(out, obj->pos, from);
        } else if (other != 0) {
            Sub3(out, obj->pos, other->pos);
        } else {
            out[0] = -obj->dx;
            out[2] = -obj->dz;
        }
    }
    len = out[0] * out[0] + out[2] * out[2];
    out[1] = 0.0f;
    if (!(len < 2.3841858e-07f)) {
        root = sqrtf(len);
        len = one / root;
        out[0] = len * out[0];
        out[2] = len * out[2];
    }
    k = RandRange(0.7f, 1.3f);
    f = k * speed;
    out[0] = out[0] * f;
    out[1] = k * spread;
    out[2] = out[2] * f;
    out[5] = 0.0f;
    out[4] = 0.0f;
    out[6] = -1.0f / speed;
}
