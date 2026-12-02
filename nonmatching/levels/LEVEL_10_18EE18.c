/* Provisional C reconstruction.
 * LEVEL_10.REL 0x18EE18 336/336 bytes, first differing word +0x4, 57 differing words.
 * Profile pinned, assembler gnu-ee-trial, -quiet -O2 -G0.
 * Recover the emitter query's output bound and compare matrix and emitter liveness at the first divergent register save.
 */

typedef struct {
    float elements[16];
} Matrix;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x0, x1, y0, y1, z0, z1, scale;
    int tag;
} Cfg;

typedef struct {
    char pad[0x28];
    int count;
} Emitter;

extern Vec3 D_0022C6D8;
extern Cfg D_0022C6F8;
extern char D_0022C718[];
extern Emitter D_003A0120;
extern void *D_002114E4;
extern void func_123D68(Vec3 *, const Matrix *, const Vec3 *);
extern void func_071830(void *, void *);
extern void func_035618(Emitter *, Matrix *, float **);
extern void func_18FA88(void *, float *, Cfg *, int, float);

void func_18EE18(Matrix *matrix)
{
    union {
        Matrix matrix;
        struct {
            float basis[12];
            Vec3 position;
            float w;
        } transform;
    } copy;
    float *positions[16];
    Emitter *emitter = &D_003A0120;
    int i;

    copy.matrix.elements[8] = matrix->elements[8];
    copy.matrix.elements[9] = matrix->elements[9];
    copy.matrix.elements[10] = matrix->elements[10];
    copy.matrix.elements[11] = matrix->elements[11];
    copy.matrix.elements[0] = matrix->elements[0];
    copy.matrix.elements[1] = matrix->elements[1];
    copy.matrix.elements[2] = matrix->elements[2];
    copy.matrix.elements[3] = matrix->elements[3];
    copy.matrix.elements[4] = matrix->elements[4];
    copy.matrix.elements[5] = matrix->elements[5];
    copy.matrix.elements[6] = matrix->elements[6];
    copy.matrix.elements[7] = matrix->elements[7];
    copy.matrix.elements[12] = matrix->elements[12];
    copy.matrix.elements[13] = matrix->elements[13];
    copy.matrix.elements[14] = matrix->elements[14];
    copy.matrix.elements[15] = matrix->elements[15];
    func_123D68(&copy.transform.position, matrix, &D_0022C6D8);
    func_071830(&copy.matrix, D_0022C718);
    func_035618(emitter, matrix, positions);
    for (i = 0; i < emitter->count; i++) {
        func_18FA88(D_002114E4, positions[i], &D_0022C6F8, 32, 32.0f);
    }
}
