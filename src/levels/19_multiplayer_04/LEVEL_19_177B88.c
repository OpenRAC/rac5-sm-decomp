/* RAC5 role
 * Symbol: func_177B88
 * Name: SuckCannonManager_Update
 * Kind: descriptive
 * Subsystem: Weapons / Suck Cannon
 * Confidence: high
 * Behavior: Updates the objects that a Suck Cannon is pulling in, in a
 *   multiplayer level. A manager without an owner first claims one of the two
 *   players that has no manager yet. The progress of each caught object then
 *   grows by 0.15 per call; meanwhile it moves from its starting point to the
 *   muzzle, spins around its stored axis and shrinks towards a tenth of its
 *   size. When the progress reaches one, its class id, size and a flag are
 *   stored as a new shot, the ammunition count rises, the object is removed
 *   and the last entry of the list takes its place.
 * Evidence: The function is the update slot of the class SuckCannonManager.
 *   func_113490 returns the player of an index, D_001BF5A0 holds the manager
 *   of each player, the weapon of the owner is checked for the class value
 *   0x63670C2B of SuckCannon, and func_021D08 is the lookup of a gadget
 *   record, here for gadget 12.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x177B88; one complete USA placement
 */

/* LEVEL_19.REL:0x177B88 */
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
    unsigned char state_45;
    char pad_46[2];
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

extern const Vec3 D_001BF560;
extern Object *D_001BF5A0[2];

extern float sqrtf(float x);
extern int func_015320(Object *owner, int gadget, Object *object, int mode);
extern GadgetRecord *func_021D08(int gadget, int bank);
extern void func_06F9A8(Object *object, int notify);
extern void func_103530(Mat4 *out, const Vec3 *axis, float angle);
extern void func_104488(Mat4 *out, const Mat4 *a, const Mat4 *b);
extern void func_104C00(Vec3 *out, const Mat4 *matrix, const Vec3 *in);
extern Object *func_113490(int index);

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

void func_177B88(Object *manager)
{
    CaptureState *state = manager->state;
    Object *cannon;
    Object *player;
    unsigned int i;
    int index;

    if (state->owner == 0) {
        for (index = 0; index < 2; index++) {
            player = func_113490(index);
            if (player != 0 && D_001BF5A0[index] == 0) {
                state->owner = player;
                D_001BF5A0[index] = manager;
                break;
            }
        }
        manager->state_45 = 0;
    }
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
            record = func_021D08(12, state->owner->gadget_bank);
            state->shots[record->ammo].id = object->class_40->variants[object->variant].id;
            state->shots[record->ammo].scale = state->captures[i].scale;
            state->shots[record->ammo].has_data = object->data_48 != 0;
            record->ammo++;
            Orthonormalize(&object->matrix);
            func_06F9A8(object, 1);
            if (state->count != 0) {
                state->captures[i].object = state->captures[state->count].object;
                state->captures[i].progress = state->captures[state->count].progress;
                state->captures[i].spin = state->captures[state->count].spin;
                state->captures[i].scale = state->captures[state->count].scale;
                Copy(&state->captures[i].start, &state->captures[state->count].start);
                Copy(&state->captures[i].axis, &state->captures[state->count].axis);
                i--;
            }
            func_015320(manager->state->owner, 12, object, 3);
        } else if (cannon != 0) {
            Vec3 muzzle;
            Vec3 offset;
            Mat4 rotation;
            float size;

            func_104C00(&muzzle, &cannon->matrix, &D_001BF560);
            Sub(&offset, &muzzle, &cannon->matrix.position.v);
            func_103530(&rotation, &state->captures[i].axis, state->captures[i].spin);
            Orthonormalize(&object->matrix);
            func_104488(&object->matrix, &object->matrix, &rotation);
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
