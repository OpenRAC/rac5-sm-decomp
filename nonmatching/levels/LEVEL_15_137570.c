/* LEVEL_15.REL USA 0x137570.
 * Isolated pinned route, GNU EE assembler. 240/260 linked bytes, 65 unequal words, first +0x0.
 * Trace the negative-origin snapshot through the subsequent helper calls to establish its original storage and live range.
 */
typedef struct {
    float x, y, z;
} Vector;

typedef struct {
    float values[12];
} Matrix;

typedef struct Drawable Drawable;
typedef struct {
    char pad00[0x30];
    short offset;
    char pad32[2];
    void (*update)(void *self);
} Callbacks;

struct Drawable {
    Callbacks *callbacks;
};

typedef struct {
    void *object;
    char pad04[0x64];
    Drawable *drawable;
    char pad6C[0x18];
    Vector position;
    char pad90[0xC];
    Matrix matrix;
    char padCC[0x68];
    float elapsed;
} State;

extern const Vector D_00171B20;
extern State D_002F4F88;
extern void func_136CE0(void);
extern void func_0EC9F8(float *out, void *unused, const float *source, float x, float y, float z);
extern void func_0E9818(void *object, const Matrix *matrix);
extern void func_1370A0(void);
extern void func_0F7468(Vector *position);
extern void func_1353E8(void);
extern void func_134CF8(void);

static __inline__ const float *min_ref(const float *a, const float *b)
{
    return *a < *b ? a : b;
}

void func_137570(void)
{
    Matrix matrix;
    Drawable *drawable;
    Callbacks *callbacks;
    float elapsed;
    float limit = 1.0f;

    func_136CE0();
    func_0EC9F8(matrix.values, 0, D_002F4F88.matrix.values,
                -D_00171B20.x, -D_00171B20.y, -D_00171B20.z);
    func_0E9818(D_002F4F88.object, &matrix);
    func_1370A0();
    func_0F7468(&D_002F4F88.position);
    drawable = D_002F4F88.drawable;
    callbacks = drawable->callbacks;
    callbacks->update((char *)drawable + callbacks->offset);
    func_1353E8();
    func_134CF8();

    elapsed = D_002F4F88.elapsed + 0.16666667f;
    D_002F4F88.elapsed = *min_ref(&elapsed, &limit);
}
