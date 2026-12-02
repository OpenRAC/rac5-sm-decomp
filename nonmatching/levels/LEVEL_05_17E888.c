/* USA LEVEL_05.REL body at 0x17E888. Retained C reconstruction.
 * Linked using the pinned compiler route and GNU EE as.
 * 440 of 464 bytes, 100 differing words.
 * First differing word at +0x34 in the representative placement.
 * Recover the retail channel-loop form and the effect argument types.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 axis[4];
} Transform;

typedef struct {
    float first, second;
} Pair;

typedef struct {
    int kind;
    Vec3 *matrix;
    Pair range;
    Pair scale;
    unsigned int color;
} EffectParams;

extern unsigned int D_001E57F4;
extern int D_001F76F4;
extern const Pair D_00210960;
extern int D_002884E8[];
extern int D_002884F0[];
extern int D_002884F8[];
extern char D_003829F8[];
extern void func_11F8B8(Vec3 *out, Vec4 *source);
extern int func_095FD0(int key, int size, int mode, int unused,
                       int flags, int effect, unsigned int channel);
extern void *retail_memset(void *, int, unsigned int) __asm__("memset");

void func_17E888(Transform *object, float length)
{
    Vec3 matrix[4];
    EffectParams params;
    Pair range;
    Pair scale;
    unsigned int channel = 0;

    func_11F8B8(matrix, object->axis);
    matrix[2].x *= length;
    matrix[2].y *= length;
    matrix[2].z *= length;
    matrix[3].x += object->axis[2].x * 2.5f;
    matrix[3].y += object->axis[2].y * 2.5f;
    matrix[3].z += object->axis[2].z * 2.5f;
    retail_memset(&range, 0, sizeof(range));
    scale = D_00210960;
    params.kind = 15;
    params.matrix = matrix;
    params.range = range;
    params.scale = scale;
    params.color = 0xFFFFFFFF;

    do {
        if (D_001E57F4 & (1U << channel)) {
            D_002884E8[channel] = 0;
            D_002884F0[channel] = 0;
            D_002884F8[channel] = -1;
            func_095FD0((int)D_003829F8, 30, D_001F76F4, 0, 0, (int)&params, channel);
        }
    } while (++channel == 0);
}
