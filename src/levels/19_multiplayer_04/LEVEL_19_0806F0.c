/* RAC5 role
 * Symbol: func_0806F0
 * Name: UpdateClipPlanes
 * Kind: descriptive
 * Subsystem: Camera / Culling
 * Confidence: high
 * Behavior: When the dirty flag is set, multiplies two matrices and extracts
 *   the six clip planes of the result into a global table, each from the
 *   fourth column plus or minus one of the first three. Every plane whose
 *   normal is longer than 0.0001 is divided by that length. The flag is then
 *   cleared.
 * Evidence: func_104488 fills a local matrix from D_001F6CC0 and D_001F6C80,
 *   the six planes are stored in order at D_001F6C10, and D_001A5488 is tested
 *   first and cleared last. That the two matrices are the projection and the
 *   view is inferred from this use.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x0806F0; 14 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x0806F0 */
typedef struct {
    float x;
    float y;
    float z;
    float w;
} Plane;

typedef struct {
    float m[4][4];
} Matrix;

extern unsigned char D_001A5488;
extern Plane D_001F6C10[6];
extern Matrix D_001F6C80;
extern Matrix D_001F6CC0;
extern void func_104488(Matrix *out, Matrix *left, Matrix *right);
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

void func_0806F0(void)
{
    Matrix clip;
    unsigned int i;

    if (D_001A5488) {
        func_104488(&clip, &D_001F6CC0, &D_001F6C80);
        ExtractPlanes(D_001F6C10, &clip);
        for (i = 0; i < 6; i++) {
            NormalizePlane(&D_001F6C10[i]);
        }
        D_001A5488 = 0;
    }
}
