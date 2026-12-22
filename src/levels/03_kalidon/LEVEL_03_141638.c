/* RAC5 role
 * Symbol: func_141638
 * Name: PlaceHeroWithMatrix
 * Kind: descriptive
 * Subsystem: Hero / Placement
 * Confidence: medium
 * Behavior: Places the hero with the matrix stored after the first word of
 *   the second argument. It does nothing and returns 0 when the first
 *   argument, the source, the hero or its attached matrix is missing.
 *   Otherwise it copies the matrix, normalizes the third axis, rebuilds the
 *   other two axes with cross products, copies the height into two saved
 *   values and copies the result to the attached matrix. It then resets
 *   several camera values and snaps the camera to the position and direction
 *   of the hero. Returns 1.
 * Evidence: D_0024FFC0 is the hero record with its matrix at +0 and the
 *   attached matrix pointer at +0x59C. func_003198 stores a new target vector
 *   with a snap flag, and func_0033A8 and func_0038F0 receive the third axis.
 *   The camera meaning comes from these accepted functions.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x141638; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x141638 */
typedef struct Matrix {
    float m[4][4];
} Matrix;

typedef struct Source {
    int id;
    Matrix mtx;
} Source;

typedef struct Hero {
    Matrix mtx;
    char pad_040[0x29C];
    float groundY;
    float lastY;
    char pad_2E4[0x2B8];
    Matrix *node;
} Hero;

extern Hero D_0024FFC0;

extern float sqrtf(float x);
extern void func_03A0C0(Hero *hero);
extern void func_003720(int a, int b, float x, float y);
extern void func_0039D0(int a, float value, int b);
extern void func_003A00(int a, float value, int b);
extern void func_003A28(int a, float value, int b);
extern void func_003198(float rate, float *pos, int snap);
extern void func_0033A8(float *dir);
extern void func_0038F0(float *dir, int a, int b, float value);

static __inline__ void CopyMatrix(Matrix *d, const Matrix *s)
{
    d->m[2][0] = s->m[2][0];
    d->m[2][1] = s->m[2][1];
    d->m[2][2] = s->m[2][2];
    d->m[2][3] = s->m[2][3];
    d->m[0][0] = s->m[0][0];
    d->m[0][1] = s->m[0][1];
    d->m[0][2] = s->m[0][2];
    d->m[0][3] = s->m[0][3];
    d->m[1][0] = s->m[1][0];
    d->m[1][1] = s->m[1][1];
    d->m[1][2] = s->m[1][2];
    d->m[1][3] = s->m[1][3];
    d->m[3][0] = s->m[3][0];
    d->m[3][1] = s->m[3][1];
    d->m[3][2] = s->m[3][2];
    d->m[3][3] = s->m[3][3];
}

static __inline__ void Normalize(float *v)
{
    float len = v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
    float inv;

    if (len < 2.384185791015625e-07f) {
        return;
    }
    len = sqrtf(len);
    inv = 1.0f / len;
    v[0] *= inv;
    v[1] *= inv;
    v[2] *= inv;
}

static __inline__ void Cross(float *d, const float *a, const float *b)
{
    d[0] = a[1] * b[2] - a[2] * b[1];
    d[1] = a[2] * b[0] - a[0] * b[2];
    d[2] = a[0] * b[1] - a[1] * b[0];
}

int func_141638(int enable, Source *src)
{
    Hero *hero;

    if (enable == 0 || src == 0) {
        return 0;
    }
    hero = &D_0024FFC0;
    if (hero == 0 || hero->node == 0) {
        return 0;
    }
    func_03A0C0(hero);
    CopyMatrix(&hero->mtx, &src->mtx);
    Normalize(hero->mtx.m[2]);
    Cross(hero->mtx.m[0], hero->mtx.m[1], hero->mtx.m[2]);
    hero->mtx.m[0][3] = 0.0f;
    Normalize(hero->mtx.m[0]);
    Cross(hero->mtx.m[1], hero->mtx.m[2], hero->mtx.m[0]);
    hero->mtx.m[1][3] = 0.0f;
    hero->lastY = hero->groundY = hero->mtx.m[3][1];
    CopyMatrix(hero->node, &hero->mtx);
    func_003720(99, 3, 6.0f, 1.0f);
    func_0039D0(0, 1.0f, 3);
    func_003A00(0, 1.0f, 3);
    func_003A28(0, 1.0f, 3);
    func_003198(0.0f, hero->mtx.m[3], 1);
    func_0033A8(hero->mtx.m[2]);
    func_0038F0(hero->mtx.m[2], 0, 3, 1.0f);
    return 1;
}
