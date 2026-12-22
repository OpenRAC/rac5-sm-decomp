/* RAC5 role
 * Symbol: func_1C97C8
 * Name: PushPointOutOfBox
 * Kind: descriptive
 * Subsystem: Collision / Push out
 * Confidence: medium
 * Behavior: Transforms a global point into the space of an object and tests
 *   it against a box given by three half sizes. When the point is inside, it
 *   is moved to a face of the box on the X and Z axes, on the side it is
 *   already on, and transformed back.
 * Evidence: The point is read and written at D_0024AA40 plus 0x30.
 *   func_129870 prepares a matrix from the object and func_129108 applies a
 *   matrix to a point; which object owns the global point is not established.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x1C97C8; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x1C97C8 */
typedef struct { float f[4]; } Vec4;
typedef struct { float m[16]; } Matrix;
typedef struct { float v[4]; } Vector;
extern Vec4 D_0024AA40[];
extern void func_129870(Matrix *out, void *obj, int mode);
extern void func_129108(Vec4 *dst, Matrix *mat, Vector *vec);

void func_1C97C8(void *obj, float *h)
{
    Matrix m;
    Vec4 p;
    Vec4 *gp;
    Vec4 *base;
    func_129870(&m, obj, 0);
    base = D_0024AA40;
    gp = base + 3;
    m.m[3] = 0.0f;
    m.m[7] = 0.0f;
    m.m[11] = 0.0f;
    m.m[15] = 1.0f;
    func_129108(&p, &m, (Vector *)gp);
    if (-h[0] < p.f[0] && p.f[0] < h[0] && -h[1] < p.f[1] && p.f[1] < h[1] && -h[2] < p.f[2] && p.f[2] < h[2]) {
        if (-h[0] < p.f[0] && p.f[0] < 0.0f)
            p.f[0] = -h[0];
        else if (p.f[0] < h[0] && 0.0f <= p.f[0])
            p.f[0] = h[0];
        if (-h[2] < p.f[2] && p.f[2] < 0.0f)
            p.f[2] = -h[2];
        else if (p.f[2] < h[2] && 0.0f <= p.f[2])
            p.f[2] = h[2];
        func_129108(gp, (Matrix *)obj, (Vector *)&p);
    }
}
