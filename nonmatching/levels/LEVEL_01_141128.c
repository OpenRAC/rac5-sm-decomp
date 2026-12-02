/* USA LEVEL_01:141128 under gnu-ee-trial-divpad / gnu-ee-trial (-quiet -O2 -G0).
 * 668 of 704 bytes, 164 differing words from +0x0.
 * Reopen when the allocation-helper contracts and the original vector
 * temporaries are reconciled. The named math calls still move with scheduling.
 */

/* Agent Lasers initialization. A partial allocation is unwound by its teardown. */
typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    unsigned int status;
    char pad_04[4];
    unsigned int color;
    Vec3 position;
    float extent;
    union {
        unsigned int color;
        float sine;
    } orientation;
    float cosine;
    char pad_24[8];
    float end_extent;
} LaserUnit;

typedef struct {
    LaserUnit *main_unit;
    char pad_04[0xC];
    LaserUnit *units[5];
} LaserState;

typedef struct {
    char pad_00[0x20];
    Vec3 axis;
    char pad_2C[4];
    Vec3 position;
    char pad_3C[0x58 - 0x3C];
    LaserState *laser;
    char pad_5C[0x70 - 0x5C];
    float timer;
} Obj;

typedef struct {
    char pad_00[0x1C];
    unsigned short main_kind;
    char pad_1E[0x38 - 0x1E];
    unsigned short unit_kind;
} LaserConfig;

extern LaserConfig D_00297DC0;
extern void *func_093BC8(int a, int b, unsigned int kind, int mode);
extern LaserUnit *func_093988(int a, int b, unsigned int kind, int mode);
extern void func_1413E8(Obj *obj);
extern void func_141690(Obj *obj);
extern int rand(void);
extern float cosf(float angle);
extern float sqrtf(float value);

static __inline__ void scale(Vec3 *out, const Vec3 *in, float factor)
{
    out->x = in->x * factor;
    out->y = in->y * factor;
    out->z = in->z * factor;
}

static __inline__ void add(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

int func_141128(Obj *obj)
{
    LaserState *laser = obj->laser;
    LaserUnit *unit;
    Vec3 position;
    Vec3 increment;
    unsigned int i;

    unit = func_093BC8(3, 1, D_00297DC0.main_kind, 1);
    laser->main_unit = unit;
    if (unit == 0)
        return 0;

    unit->status = 0;
    unit->end_extent = 0.05f;
    unit->color = 0xFFFFFFFF;
    /* The main unit has a second color word where the small units store sine. */
    unit->orientation.color = 0xFFFFFFFF;
    unit->extent = 0.05f;
    func_141690(obj);

    obj->timer = 0.0f;
    scale(&position, &obj->axis, -0.375f);
    add(&position, &obj->position, &position);
    scale(&increment, &obj->axis, 0.15f);

    for (i = 0; i < 5; ++i) {
        float angle;
        float cosine;
        float sine;

        unit = func_093988(0, 1, D_00297DC0.unit_kind, 1);
        laser->units[i] = unit;
        if (unit == 0) {
            func_1413E8(obj);
            return 0;
        }

        unit->status = 0;
        unit->extent = 0.6f;
        unit->color = 0x5522AADD;
        angle = ((float)rand() * 0x1p-31f) * 6.28318548202514648f
                - 3.14159274101257324f;
        cosine = cosf(angle);
        sine = sqrtf(1.0f - cosine * cosine);
        unit->orientation.sine = angle < 0.0f ? -sine : sine;
        unit->cosine = cosine;
        unit->position.x = position.x;
        unit->position.y = position.y;
        unit->position.z = position.z;
        add(&position, &position, &increment);
    }
    return 1;
}
