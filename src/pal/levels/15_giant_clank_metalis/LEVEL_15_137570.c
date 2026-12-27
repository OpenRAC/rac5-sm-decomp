/* RAC5 role
 * Symbol: func_137570
 * Name: UpdateMainObject
 * Kind: inferred
 * Subsystem: Giant Clank / Main object update
 * Confidence: medium
 * Behavior: Runs one update of the object state at D_002F4F88. It moves the
 *   stored transform by the negated offset D_00171B20 and writes it to the
 *   main matrix, refreshes the colour, copies a point of the state to a
 *   global, calls method 6 of the attached object and two further updates, and
 *   raises a float by one sixth up to 1.
 * Evidence: func_0EC9F8 translates a transform by a vector, func_0E9818
 *   expands it into a 4 by 4 matrix, and func_1370A0 updates the colour of the
 *   same state. The purpose of the raised float is not established.
 * Scope: SCES_550.19, LEVEL_15.REL + 0x138C68
 */

/* LEVEL_15.REL:0x138C68 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    Vec3 right;
    Vec3 up;
    Vec3 forward;
    Vec3 position;
} Transform;

typedef struct {
    short adjust;
    short index;
    void (*function)(void *self);
} Method;

typedef struct {
    Method *methods;
} Object;

typedef struct {
    void *matrix;
    char pad_04[0x68 - 0x04];
    Object *object;
    char pad_6C[0x84 - 0x6C];
    Vec3 v_84;
    char pad_90[0x9C - 0x90];
    Transform transform;
    char pad_CC[0x134 - 0xCC];
    float fade;
} Global;

extern Global D_002F4F88;
extern Vec3 D_00171B20;

extern void func_136CE0(void);
extern void func_0EC9F8(Transform *out, void *unused, const Transform *in, float x, float y, float z);
extern void func_0E9818(void *matrix, const Transform *transform);
extern void func_1370A0(void);
extern void func_0F7468(Vec3 *v);
extern void func_1353E8(void);
extern void func_134CF8(void);

static __inline__ const float *Min(const float *a, const float *b)
{
    return *a < *b ? a : b;
}

static __inline__ void Negate(Vec3 *out, const Vec3 *v)
{
    out->x = -v->x;
    out->y = -v->y;
    out->z = -v->z;
}

static __inline__ void Translate(Transform *out, const Transform *in, const Vec3 *v)
{
    func_0EC9F8(out, 0, in, v->x, v->y, v->z);
}

void func_137570(void)
{
    Vec3 offset;
    Transform transform;
    float next;
    float limit;
    Object *object;

    func_136CE0();
    Negate(&offset, &D_00171B20);
    Translate(&transform, &D_002F4F88.transform, &offset);
    func_0E9818(D_002F4F88.matrix, &transform);
    func_1370A0();
    func_0F7468(&D_002F4F88.v_84);
    object = D_002F4F88.object;
    object->methods[6].function((char *)object + object->methods[6].adjust);
    func_1353E8();
    func_134CF8();
    next = D_002F4F88.fade + (0.16666667f * STEP);
    limit = 1.0f;
    D_002F4F88.fade = *Min(&next, &limit);
}
