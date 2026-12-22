/* RAC5 role
 * Symbol: func_092128
 * Name: UpdateClipPlanes
 * Kind: descriptive
 * Subsystem: Camera / Culling
 * Confidence: high
 * Behavior: When the dirty flag is set, multiplies two matrices and extracts
 *   the six clip planes of the result into a global table, each from the
 *   fourth column plus or minus one of the first three. Every plane whose
 *   normal is longer than 0.0001 is divided by that length. The flag is then
 *   cleared.
 * Evidence: func_1310E8 fills a local matrix from D_0025AEC0 and D_0025AE80,
 *   the six planes are stored in order at D_0025AE10, and D_0020F798 is tested
 *   first and cleared last. That the two matrices are the projection and the
 *   view is inferred from this use.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x092128; 14 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x092128 */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} Plane;

typedef struct {
    float m[4][4];
} Matrix;

extern unsigned char D_0020F798;
extern Plane D_0025AE10[6];
extern Matrix D_0025AE80;
extern Matrix D_0025AEC0;
extern void func_1310E8(Matrix *out, Matrix *left, Matrix *right);
extern float sqrtf(float x);

static __inline__ void ExtractPlanes(Plane *planes, Matrix *t)
{
    planes[0].x = t->m[0][3] + t->m[0][0];
    planes[0].y = t->m[1][3] + t->m[1][0];
    planes[0].z = t->m[2][3] + t->m[2][0];
    planes[0].w = t->m[3][3] + t->m[3][0];
    planes[1].x = t->m[0][3] - t->m[0][0];
    planes[1].y = t->m[1][3] - t->m[1][0];
    planes[1].z = t->m[2][3] - t->m[2][0];
    planes[1].w = t->m[3][3] - t->m[3][0];
    planes[2].x = t->m[0][3] + t->m[0][1];
    planes[2].y = t->m[1][3] + t->m[1][1];
    planes[2].z = t->m[2][3] + t->m[2][1];
    planes[2].w = t->m[3][3] + t->m[3][1];
    planes[3].x = t->m[0][3] - t->m[0][1];
    planes[3].y = t->m[1][3] - t->m[1][1];
    planes[3].z = t->m[2][3] - t->m[2][1];
    planes[3].w = t->m[3][3] - t->m[3][1];
    planes[4].x = t->m[0][3] + t->m[0][2];
    planes[4].y = t->m[1][3] + t->m[1][2];
    planes[4].z = t->m[2][3] + t->m[2][2];
    planes[4].w = t->m[3][3] + t->m[3][2];
    planes[5].x = t->m[0][3] - t->m[0][2];
    planes[5].y = t->m[1][3] - t->m[1][2];
    planes[5].z = t->m[2][3] - t->m[2][2];
    planes[5].w = t->m[3][3] - t->m[3][2];
}

static __inline__ void NormalizePlane(Plane *p)
{
    float lengthSq = p->x * p->x + p->y * p->y + p->z * p->z;
    float length = sqrtf(lengthSq);

    if (length > 0.0001f) {
        length = 1.0f / length;
        p->x = p->x * length;
        p->y = p->y * length;
        p->z = p->z * length;
        p->w = p->w * length;
    }
}

void func_092128(void)
{
    Matrix clip;
    unsigned int i;

    if (D_0020F798) {
        func_1310E8(&clip, &D_0025AEC0, &D_0025AE80);
        ExtractPlanes(D_0025AE10, &clip);
        for (i = 0; i < 6; i++) {
            NormalizePlane(&D_0025AE10[i]);
        }
        D_0020F798 = 0;
    }
}
