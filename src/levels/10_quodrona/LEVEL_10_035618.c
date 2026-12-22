/* RAC5 role
 * Symbol: func_035618
 * Name: PlaceEmitterEntries
 * Kind: inferred
 * Subsystem: Effects / Emitter
 * Confidence: medium
 * Behavior: Builds a local matrix from the given one, scaled by the inverse
 *   length of its third axis, and visits every entry of the emitter. For each
 *   entry it draws a random seed, lets func_034DF8 derive a sample from the
 *   entry and the matrix, creates the object with func_034F58 and, when an
 *   output array is given, stores the returned handle in it.
 * Evidence: The emitter keeps its entry array at 0x20 (0xE4 bytes each) and
 *   its count at 0x28; func_034DF8 steps a random generator from the seed and
 *   func_034F58 returns the created object's handle or 0. The kind of object
 *   created is still unknown.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x035618; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x035618 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad00[0xD8];
    char source[0xC];
} Entry;

typedef struct {
    char pad00[0x20];
    Entry *entries;
    char pad24[4];
    int count;
} Emitter;

typedef struct {
    float m[12];
} Matrix;

typedef struct {
    float words[4];
} Sample;

extern float sqrtf(float value);
extern int rand(void);
extern void func_126D38(Matrix *out, void *unused, Matrix *in, float x, float y, float z);
extern float func_034DF8(Sample *sample, Emitter *emitter, void *source, float *transform, float size, float seed);
extern int func_034F58(Emitter *emitter, int index, Matrix *transform, float size, Sample *sample, int mode);

static __inline__ float Length(Vec3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ int PlaceEntry(Emitter *emitter, int index, Matrix *matrix, Sample *sample, float size)
{
    float seed = (float)rand();

    func_034DF8(sample, emitter, emitter->entries[index].source, matrix->m, size, seed);
    return func_034F58(emitter, index, matrix, size, sample, 0);
}

void func_035618(Emitter *emitter, Matrix *in, int *output)
{
    Matrix matrix;
    Sample sample;
    float size;
    float inv;
    int i;
    int handle;

    size = Length((Vec3 *)&in->m[8]);
    inv = 1.0f / size;
    func_126D38(&matrix, 0, in, inv, inv, inv);
    for (i = 0; i < emitter->count; i++) {
        handle = PlaceEntry(emitter, i, &matrix, &sample, size);
        if (output != 0) {
            output[i] = handle;
        }
    }
}
