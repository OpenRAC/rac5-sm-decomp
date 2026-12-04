/* USA LEVEL_02:0x1C0860. Runs the update hook installed at +0xDC in the policy record.
 * The GNU EE divpad profile at -O2 -G0 links 804 of 836 bytes, with 200
 * differing words from +0x0. Revisit the matrix lanes and the placement of
 * both named sqrtf calls before changing the dispatch or schedule.
 */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 row[4];
} Mat;

typedef struct {
    char pad[0x30];
    float position[4];
    char pad40[4];
    union {
        unsigned int word;
        unsigned char byte[4];
    } mode;
} Obj;

extern Vec4 D_0022CE08;
extern char D_0022ED80[];
extern int D_0022F770;

extern float func_083378(Obj *);
extern void func_1C0248(Obj *);
extern float func_083888(Obj *, Mat *, int);
extern int func_014EC0(char *, float, float, float);
extern int func_028A78(void);
extern int func_01AE10(int, int, float *, int, int, float, float);

static inline void Cross3(Vec4 *out, const Vec4 *a, const Vec4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
    out->w = 0.0f;
}

static inline void Normalize3(Vec4 *v)
{
    float lengthSquared = (v->x * v->x + v->y * v->y) + v->z * v->z;

    if (!(lengthSquared < 2.3841858e-7f)) {
        float inverseLength = 1.0f / __builtin_sqrtf(lengthSquared);
        v->x *= inverseLength;
        v->y *= inverseLength;
        v->z *= inverseLength;
    }
}

void func_1C0860(Obj *object)
{
    Mat matrix;
    float phase;

    if ((object->mode.word & 0x00FFFF00u) == 0xF00u &&
        1.1f <= func_083378(object)) {
        func_1C0248(object);
        return;
    }
    if (object->mode.byte[1] != 0x12)
        return;
    phase = func_083378(object);
    if (!(0.26666668f <= phase && phase <= 0.43333334f))
        return;

    func_083888(object, &matrix, 15);
    matrix.row[2].x = matrix.row[0].x;
    matrix.row[2].y = 0.0f;
    matrix.row[2].z = matrix.row[0].z;
    Normalize3(&matrix.row[2]);

    Cross3(&matrix.row[0], &D_0022CE08, &matrix.row[2]);
    Normalize3(&matrix.row[0]);
    Cross3(&matrix.row[1], &matrix.row[2], &matrix.row[0]);

    matrix.row[3].y = object->position[1];
    if (func_014EC0((char *)&matrix, 0.6f, 2.25f, 0.5f)) {
        int index = func_028A78();
        const char *entry = D_0022ED80 + (D_0022F770 - 1) * 64 + index * 16;
        float unused = *(const float *)(entry + 0x24);

        func_01AE10(2, 1, object->position, 0, (int)object, unused, 0.0f);
    }
}
