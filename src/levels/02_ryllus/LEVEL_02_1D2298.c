/* RAC5 role
 * Symbol: func_1D2298
 * Name: PushPointOutOfBox
 * Kind: descriptive
 * Subsystem: Collision / Push out
 * Confidence: medium
 * Behavior: Transforms a global point into the space of an object and tests
 *   it against a box given by three half sizes. When the point is inside, it
 *   is moved to a face of the box on the X and Z axes, on the side it is
 *   already on, and transformed back.
 * Evidence: The point is read and written at D_0024C650 plus 0x30.
 *   func_12CBC8 prepares a matrix from the object and func_12C460 applies a
 *   matrix to a point; which object owns the global point is not established.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1D2298; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x1D2298 */
typedef struct { float f[4]; } Vec4;
typedef struct { float m[16]; } Matrix;
typedef struct { float v[4]; } Vector;
extern Vec4 D_0024C650[];
extern void func_12CBC8(Matrix *out, void *obj, int mode);
extern void func_12C460(Vec4 *dst, Matrix *mat, Vector *vec);

void func_1D2298(void *obj, float *h)
{
    Matrix m;
    Vec4 p;
    Vec4 *gp;
    Vec4 *base;
    func_12CBC8(&m, obj, 0);
    base = D_0024C650;
    gp = base + 3;
    m.m[3] = 0.0f;
    m.m[7] = 0.0f;
    m.m[11] = 0.0f;
    m.m[15] = 1.0f;
    func_12C460(&p, &m, (Vector *)gp);
    if (-h[0] < p.f[0] && p.f[0] < h[0] && -h[1] < p.f[1] && p.f[1] < h[1] && -h[2] < p.f[2] && p.f[2] < h[2]) {
        if (-h[0] < p.f[0] && p.f[0] < 0.0f)
            p.f[0] = -h[0];
        else if (p.f[0] < h[0] && 0.0f <= p.f[0])
            p.f[0] = h[0];
        if (-h[2] < p.f[2] && p.f[2] < 0.0f)
            p.f[2] = -h[2];
        else if (p.f[2] < h[2] && 0.0f <= p.f[2])
            p.f[2] = h[2];
        func_12C460(gp, (Matrix *)obj, (Vector *)&p);
    }
}
