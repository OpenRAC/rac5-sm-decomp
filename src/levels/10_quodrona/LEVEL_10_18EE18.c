/* RAC5 role
 * Symbol: func_18EE18
 * Name: SpawnBurstAtEmitterEntries
 * Kind: inferred
 * Subsystem: Effects / Emitter
 * Confidence: medium
 * Behavior: Copies the given transform, moves the copy to the transformed
 *   point D_0022C6D8 and rotates it by D_0022C718. It then places the entries
 *   of the emitter D_003A0120 at the original transform and starts a burst of
 *   32 particles with parameter 32.0 at each position that was returned.
 *   Returns nothing.
 * Evidence: func_123D68 is the module's matrix-vector multiply, func_035618
 *   fills one output slot per emitter entry and func_18FA88 spawns randomized
 *   particles from the range record D_0022C6F8. The rotated copy is not read
 *   again in this body, and the effect's name is unknown.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x18EE18; one complete USA placement
 */

/* LEVEL_10.REL:0x18EE18 */
typedef struct {
    float x, y, z;
} Vec3;

typedef union {
    float m[16];
    struct {
        float basis[12];
        Vec3 position;
        float w;
    } row;
} Matrix;

typedef struct {
    float x0, x1, y0, y1, z0, z1, scale;
    int tag;
} Cfg;

typedef struct {
    char pad00[0x28];
    int count;
} Emitter;

extern const Vec3 D_0022C6D8;
extern Cfg D_0022C6F8;
extern char D_0022C718[];
extern Emitter D_003A0120;
extern void *D_002114E4;
extern void func_123D68(Vec3 *out, const Matrix *matrix, const Vec3 *point);
extern void func_071830(void *out, void *angles);
extern void func_035618(Emitter *emitter, Matrix *transform, float **output);
extern void func_18FA88(void *owner, float *center, Cfg *cfg, int count, float param);

static __inline__ void CopyMatrix(Matrix *out, const Matrix *in)
{
    out->m[8] = in->m[8];
    out->m[9] = in->m[9];
    out->m[10] = in->m[10];
    out->m[11] = in->m[11];
    out->m[0] = in->m[0];
    out->m[1] = in->m[1];
    out->m[2] = in->m[2];
    out->m[3] = in->m[3];
    out->m[4] = in->m[4];
    out->m[5] = in->m[5];
    out->m[6] = in->m[6];
    out->m[7] = in->m[7];
    out->m[12] = in->m[12];
    out->m[13] = in->m[13];
    out->m[14] = in->m[14];
    out->m[15] = in->m[15];
}

void func_18EE18(Matrix *transform)
{
    Matrix copy;
    float *centers[16];
    int i;

    CopyMatrix(&copy, transform);
    func_123D68(&copy.row.position, transform, &D_0022C6D8);
    func_071830(&copy, D_0022C718);
    func_035618(&D_003A0120, transform, centers);
    for (i = 0; i < D_003A0120.count; i++) {
        func_18FA88(D_002114E4, centers[i], &D_0022C6F8, 32, 32.0f);
    }
}
