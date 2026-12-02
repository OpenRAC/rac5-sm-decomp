/* 696 of 792 bytes in USA LEVEL_02, with the first difference at +0x0.
 * Revisit the matrix and class search lifetimes and the sqrtf fallback route.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 xyz;
    float w;
} Vec4;

typedef struct {
    char pad_00[0x24];
    unsigned int id;
    char pad_28[0x1C];
} ClassRecord;

typedef struct {
    char pad_00[0x34];
    ClassRecord *classes;
    unsigned int count;
} ObjectManager;

typedef struct {
    Vec4 basis[3];
    Vec4 position;
} Matrix;

typedef struct {
    Matrix matrix;
    char pad_40[0x18];
    void *state;
} Object;

extern ObjectManager *D_0021BD50;
extern Vec3 D_00240498;
extern unsigned int D_002404A8[4];
extern const float D_0022CD40[16];
extern const float D_002404D0[];
extern int D_002404E8[4];

extern void func_12C1D8(Vec3 *, Object *, Vec3 *);
extern Object *func_082E40(ClassRecord *, unsigned int, const float *, int);
extern float func_083780(Object *, Object *, int);
extern void func_12B268(Object *, Object *, Object *);
extern void func_1E48B8(Object *, void *, const float *, Vec3 *, signed char);
extern int rand(void);
extern float cosf(float);
extern float sinf(float);
extern float sqrtf(float);

static __inline__ ClassRecord *find_class(ObjectManager *manager, unsigned int id)
{
    unsigned int i;

    for (i = 0; i < manager->count; i++) {
        if (manager->classes[i].id == id)
            return &manager->classes[i];
    }
    return 0;
}

static __inline__ void set_horizontal_length(Vec3 *direction, float length)
{
    float length_squared = direction->x * direction->x + direction->z * direction->z;

    if (!(length_squared < 2.384185791015625e-7f)) {
        float factor = length / sqrtf(length_squared);
        direction->x = factor * direction->x;
        direction->z = factor * direction->z;
    }
}

void func_1D5788(Object *object)
{
    Matrix placement = object->matrix;
    unsigned int i;

    func_12C1D8(&placement.position.xyz, object, &D_00240498);

    for (i = 0; i < 4; i++) {
        unsigned int variant = D_002404A8[i];
        ClassRecord *record = find_class(D_0021BD50, 0x2F40AFE5u);
        Object *child;

        if (record == 0)
            continue;
        child = func_082E40(record, variant, D_0022CD40, 0xFF);
        if (child != 0) {
            Vec3 direction;
            float angle, horizontal_length;

            func_083780(object, child, D_002404E8[i]);
            func_12B268(child, child, object);
            direction.x = child->matrix.position.xyz.x - placement.position.xyz.x;
            direction.z = child->matrix.position.xyz.z - placement.position.xyz.z;
            angle = (float)rand() * 4.656612873077393e-10f * 0.2617993950843811f +
                    0.7853981852531433f;
            horizontal_length = cosf(angle);
            set_horizontal_length(&direction, horizontal_length);
            direction.y = sinf(angle);
            func_1E48B8(child, child->state, D_002404D0, &direction, -1);
        }
    }
}
