/* USA LEVEL_01.REL:0x08F030, 580-byte candidate.
 * GNU EE division-padding route at -O2 -G0 links 584 bytes in 14 reviewed
 * placements. The first differing word is +0x00. The Level 01 matrix call
 * and data addresses are local. Retry after confirming the plane extraction
 * live ranges and independent matrix and dirty-byte bindings in the other modules.
 */
typedef struct {
    float element[4];
} Plane;

typedef struct {
    float row[4][4];
} Matrix;

extern unsigned char D_001F62D8;
extern Plane D_00240610[6];
extern Matrix D_00240680;
extern Matrix D_002406C0;
extern void func_125128(Matrix *out, const Matrix *left, const Matrix *right);
extern float sqrtf(float);

static __inline__ void extract_planes(Plane *out, const Matrix *matrix)
{
    out[0].element[0] = matrix->row[0][3] + matrix->row[0][0];
    out[0].element[1] = matrix->row[1][3] + matrix->row[1][0];
    out[0].element[2] = matrix->row[2][3] + matrix->row[2][0];
    out[0].element[3] = matrix->row[3][3] + matrix->row[3][0];
    out[1].element[0] = matrix->row[0][3] - matrix->row[0][0];
    out[1].element[1] = matrix->row[1][3] - matrix->row[1][0];
    out[1].element[2] = matrix->row[2][3] - matrix->row[2][0];
    out[1].element[3] = matrix->row[3][3] - matrix->row[3][0];
    out[2].element[0] = matrix->row[0][3] + matrix->row[0][1];
    out[2].element[1] = matrix->row[1][3] + matrix->row[1][1];
    out[2].element[2] = matrix->row[2][3] + matrix->row[2][1];
    out[2].element[3] = matrix->row[3][3] + matrix->row[3][1];
    out[3].element[0] = matrix->row[0][3] - matrix->row[0][1];
    out[3].element[1] = matrix->row[1][3] - matrix->row[1][1];
    out[3].element[2] = matrix->row[2][3] - matrix->row[2][1];
    out[3].element[3] = matrix->row[3][3] - matrix->row[3][1];
    out[4].element[0] = matrix->row[0][3] + matrix->row[0][2];
    out[4].element[1] = matrix->row[1][3] + matrix->row[1][2];
    out[4].element[2] = matrix->row[2][3] + matrix->row[2][2];
    out[4].element[3] = matrix->row[3][3] + matrix->row[3][2];
    out[5].element[0] = matrix->row[0][3] - matrix->row[0][2];
    out[5].element[1] = matrix->row[1][3] - matrix->row[1][2];
    out[5].element[2] = matrix->row[2][3] - matrix->row[2][2];
    out[5].element[3] = matrix->row[3][3] - matrix->row[3][2];
}

void func_08F030(void)
{
    Matrix matrix;
    Plane *plane = D_00240610;
    unsigned int i;

    if (D_001F62D8) {
        func_125128(&matrix, &D_002406C0, &D_00240680);
        extract_planes(plane, &matrix);
        for (i = 0; i < 6; i++, plane++) {
            float *p = plane->element;
            float length = sqrtf(p[0] * p[0] + p[1] * p[1] + p[2] * p[2]);

            if (length > 0.0001f) {
                float scale = 1.0f / length;

                p[0] *= scale;
                p[3] *= scale;
                p[1] *= scale;
                p[2] *= scale;
            }
        }
        D_001F62D8 = 0;
    }
}
