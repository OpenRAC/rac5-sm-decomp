/* RAC5 role
 * Symbol: func_198AF8
 * Name: SuckCannonManager_Update
 * Kind: descriptive
 * Subsystem: Weapons / Suck Cannon
 * Confidence: high
 * Behavior: Updates every object that the Suck Cannon is pulling in. The
 *   progress of each one grows by 0.15 per call; meanwhile the object moves
 *   from its starting point to the muzzle, spins around its stored axis and
 *   shrinks towards a tenth of its size. When the progress reaches one, the
 *   object's class id, size and a flag are stored as a new shot, the
 *   ammunition count rises, the bolts are paid out, the object is removed, and
 *   the last entry of the list takes its place.
 * Evidence: The class callback table names this body SuckCannonManager
 *   update. The owner's held weapon is checked for the class value 0x63670C2B,
 *   which the same table gives to SuckCannon, func_0226C8 returns the gadget
 *   record of slot 12 whose word at 0x40 is the ammunition count, and
 *   func_127580 splits an amount into bolts. The entries are 0x2C bytes long
 *   and start at 8 in the manager's 0x27C-byte record.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x198AF8; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x198AF8 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    Vec3 v;
    float w;
} Row;

typedef struct {
    Row x;
    Row y;
    Row z;
    Row position;
} Mat4;

typedef struct {
    char pad_00[0x20];
    int id;
    char pad_24[4];
    float height;
    char pad_2C[8];
} ClassVariant;

typedef struct {
    char pad_00[4];
    ClassVariant *variants;
    char pad_08[0x1C];
    int tag;
    char pad_28[0x14];
    unsigned char centered;
} ObjectClass;

typedef struct Object {
    Mat4 matrix;
    ObjectClass *class_40;
    unsigned char variant;
    char pad_45[3];
    void *data_48;
    char pad_4C[0xC];
    struct CaptureState *state;
    char pad_5C[0x9C];
    int gadget_bank;
    char pad_FC[0x4A8];
    struct Object *weapon;
} Object;

typedef struct {
    Object *object;
    float scale;
    Vec3 start;
    float progress;
    Vec3 axis;
    float spin;
    unsigned int bolts;
} Capture;

typedef struct {
    float scale;
    int id;
    unsigned char has_data;
} StoredShot;

typedef struct CaptureState {
    Object *owner;
    unsigned int count;
    Capture captures[6];
    StoredShot shots[30];
} CaptureState;

typedef struct {
    char pad_00[0x40];
    int ammo;
} GadgetRecord;

extern const Vec3 D_001DC200;

extern float sqrtf(float x);
extern int func_014E98(Object *owner, int gadget, Object *object, int mode);
extern GadgetRecord *func_0226C8(int gadget, int bank);
extern void func_073A88(Object *object, int notify);
extern void func_114BD0(Mat4 *out, const Vec3 *axis, float angle);
extern void func_115DD8(Mat4 *out, const Mat4 *a, const Mat4 *b);
extern void func_116B28(Vec3 *out, const Mat4 *matrix, const Vec3 *in);
extern void func_127580(void);

static __inline__ Object *GetSuckCannon(Object *owner)
{
    Object *weapon = owner->weapon;
    Object *cannon = 0;

    if (weapon != 0) {
        if (weapon->class_40->tag == 0x63670C2B) {
            cannon = weapon;
        }
    }
    return cannon;
}

static __inline__ void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Sub(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Lerp(Vec3 *out, const Vec3 *from, const Vec3 *to, float t)
{
    out->x = (to->x - from->x) * t + from->x;
    out->y = (to->y - from->y) * t + from->y;
    out->z = (to->z - from->z) * t + from->z;
}

static __inline__ float Shrink(const float *scale, float t)
{
    return (0.1f - *scale) * t + *scale;
}

static __inline__ void AddScaled(Vec3 *v, const Vec3 *direction, float amount)
{
    v->x += direction->x * amount;
    v->y += direction->y * amount;
    v->z += direction->z * amount;
}

static __inline__ void Scale(Vec3 *v, float by)
{
    v->x *= by;
    v->y *= by;
    v->z *= by;
}

static __inline__ void Cross(Vec3 *out, const Vec3 *a, const Vec3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void SetLength(Vec3 *v, float length)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(square < 2.384185791015625e-07f)) {
        Scale(v, length / Sqrt(square));
    }
}

static __inline__ void Normalize(Vec3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(square < 2.384185791015625e-07f)) {
        Scale(v, 1.0f / Sqrt(square));
    }
}

static __inline__ void Orthonormalize(Mat4 *matrix)
{
    Normalize(&matrix->z.v);
    Cross(&matrix->x.v, &matrix->y.v, &matrix->z.v);
    matrix->x.w = 0.0f;
    Normalize(&matrix->x.v);
    Cross(&matrix->y.v, &matrix->z.v, &matrix->x.v);
    matrix->y.w = 0.0f;
}

void func_198AF8(Object *manager)
{
    CaptureState *state = manager->state;
    Object *cannon;
    unsigned int i;

    if (state->owner == 0) {
        return;
    }
    cannon = GetSuckCannon(state->owner);
    for (i = 0; i < state->count; i++) {
        Object *object = state->captures[i].object;

        if (object == 0) {
            continue;
        }
        state->captures[i].progress += 0.15f;
        if (state->captures[i].progress >= 1.0f) {
            GadgetRecord *record;

            state->count--;
            record = func_0226C8(12, state->owner->gadget_bank);
            state->shots[record->ammo].id = object->class_40->variants[object->variant].id;
            state->shots[record->ammo].scale = state->captures[i].scale;
            state->shots[record->ammo].has_data = object->data_48 != 0;
            record->ammo++;
            Orthonormalize(&object->matrix);
            ((void (*)(Object *object, unsigned int bolts))func_127580)(object, state->captures[state->count].bolts);
            func_073A88(object, 1);
            if (state->count != 0) {
                state->captures[i].object = state->captures[state->count].object;
                state->captures[i].progress = state->captures[state->count].progress;
                state->captures[i].spin = state->captures[state->count].spin;
                state->captures[i].scale = state->captures[state->count].scale;
                Copy(&state->captures[i].start, &state->captures[state->count].start);
                Copy(&state->captures[i].axis, &state->captures[state->count].axis);
                i--;
            }
            func_014E98(manager->state->owner, 12, object, 3);
        } else if (cannon != 0) {
            Vec3 muzzle;
            Vec3 offset;
            Mat4 rotation;
            float size;

            func_116B28(&muzzle, &cannon->matrix, &D_001DC200);
            Sub(&offset, &muzzle, &cannon->matrix.position.v);
            func_114BD0(&rotation, &state->captures[i].axis, state->captures[i].spin);
            Orthonormalize(&object->matrix);
            func_115DD8(&object->matrix, &object->matrix, &rotation);
            Lerp(&object->matrix.position.v, &state->captures[i].start, &muzzle, state->captures[i].progress);
            size = Shrink(&state->captures[i].scale, state->captures[i].progress);
            SetLength(&object->matrix.z.v, size);
            SetLength(&object->matrix.y.v, size);
            SetLength(&object->matrix.x.v, size);
            if (object->class_40->centered) {
                AddScaled(&object->matrix.position.v, &object->matrix.y.v,
                          object->class_40->variants[object->variant].height * -size);
            }
        }
    }
}
