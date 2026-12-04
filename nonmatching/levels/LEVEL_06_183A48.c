/* USA LEVEL_06.REL:0x183A48. Updates the endpoints and orientation of
 * the four particle records initialized by the object's setup callback.
 * Measured divpad at 976 of 980 bytes, with 189 differing words from +0x0.
 * Revisit the particle pointer and float lifetimes before the first rand call.
 */
typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad_00[0x0C];
    Vec3 start_0C;
    float width_18;
    char pad_1C[4];
    Vec3 end_20;
    float width_2C;
} Trail;

typedef struct {
    char pad_00[0x0C];
    Vec3 position_0C;
    float radius_18;
    float sine_1C;
    float cosine_20;
} Tip;

typedef struct {
    Trail *inner_00;
    Trail *outer_04;
    Trail *glow_08;
    Tip *tip_0C;
} Effects;

typedef struct {
    char pad_00[4];
    float length_04;
    Vec3 *origin_08;
} Params;

typedef struct {
    char pad_00[0x20];
    Vec3 direction_20;
    char pad_2C[4];
    Vec3 position_30;
    char pad_3C[9];
    unsigned char retracting_45;
    char pad_46[0x0E];
    Params *params_54;
    Effects *effects_58;
    char pad_5C[0x14];
    float progress_70;
} Object;

extern void func_076268(Object *object, int notify);
extern int rand(void);
extern float cosf(float);
extern float sqrtf(float);

static __inline__ void Copy(Vec3 *dest, const Vec3 *src)
{
    dest->x = src->x;
    dest->y = src->y;
    dest->z = src->z;
}

static __inline__ void Offset(Vec3 *dest, const Vec3 *pos, const Vec3 *dir, float length)
{
    dest->x = pos->x + dir->x * length;
    dest->y = pos->y + dir->y * length;
    dest->z = pos->z + dir->z * length;
}

void func_183A48(Object *object, float step)
{
    Params *params = object->params_54;
    Effects *effects = object->effects_58;
    Vec3 start;
    Vec3 end;
    Tip *tip;
    float angle;
    float cosine;
    float sine;
    float width;

    Copy(&object->position_30, params->origin_08);
    if (object->retracting_45 == 0) {
        object->progress_70 += 0.3f;
        if (object->progress_70 > 1.0f) {
            object->progress_70 = 0.0f;
            object->retracting_45 = 1;
        }
        Copy(&start, &object->position_30);
        Offset(&end, &object->position_30, &object->direction_20, params->length_04 * object->progress_70);
    } else {
        object->progress_70 += 0.15f;
        if (object->progress_70 > 1.0f) {
            func_076268(object, 1);
            return;
        }
        Offset(&start, &object->position_30, &object->direction_20, params->length_04);
        Offset(&end, &object->position_30, &object->direction_20, params->length_04 * object->progress_70);
    }
    Copy(&effects->inner_00->start_0C, &start);
    Copy(&effects->inner_00->end_20, &end);
    Copy(&effects->outer_04->start_0C, &start);
    Copy(&effects->outer_04->end_20, &end);
    Copy(&effects->glow_08->start_0C, &start);
    Copy(&effects->glow_08->end_20, &end);
    width = (float)rand() * 0x1p-31f * 0.20000001788139343f + 0.1f;
    effects->glow_08->width_2C = width;
    effects->glow_08->width_18 = width;
    tip = effects->tip_0C;
    angle = (float)rand() * 0x1p-31f * 6.2831855f + -3.1415927f;
    cosine = cosf(angle);
    sine = sqrtf(1.0f - cosine * cosine);
    if (angle < 0.0f) {
        sine = -sine;
    }
    tip->cosine_20 = cosine;
    tip->sine_1C = sine;
    width = (float)rand() * 0x1p-31f * 0.4f + 0.1f;
    effects->tip_0C->radius_18 = width;
    Copy(&effects->tip_0C->position_0C, &object->position_30);
}
