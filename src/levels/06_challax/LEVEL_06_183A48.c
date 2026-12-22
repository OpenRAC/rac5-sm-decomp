/* RAC5 role
 * Symbol: func_183A48
 * Name: Lvl06MedicTurretShotUpdate
 * Kind: descriptive
 * Subsystem: Challax / Medic turret shot
 * Confidence: high
 * Behavior: Places the shot at the current origin of its turret. While it
 *   grows it raises the progress by 0.3 per step and stretches the beam from
 *   the origin along its direction; when the progress passes one it is reset
 *   and the shot starts to shrink. There the progress rises by 0.15 per step,
 *   one end of the beam stays at full length while the other moves out from
 *   the origin to it, and the shot removes itself at the end. In every other
 *   step it copies both ends to three trail records, gives the third a random
 *   width, and gives the tip record a random rotation and size at the turret
 *   origin.
 * Evidence: This is the update slot of the Lvl06MedicTurretShot class.
 *   func_076268 removes the object, and rand, cosf and sqrtf supply the random
 *   widths and the sine and cosine of the tip. What each of the three trail
 *   records draws is not established.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x183A48; one complete USA placement
 */

/* LEVEL_06.REL:0x183A48 */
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

static __inline__ float RandRange(float lo, float hi)
{
    float range = hi - lo;

    return lo + (float)rand() * 4.656612873077393e-10f * range;
}

static __inline__ void SetAngle(Tip *tip, float angle)
{
    float c = cosf(angle);
    float n = 1.0f - c * c;
    float s = sqrtf(n);

    if (angle < 0.0f)
        s = -s;
    tip->cosine_20 = c;
    tip->sine_1C = s;
}

void func_183A48(Object *object, float step)
{
    Params *params = object->params_54;
    Effects *effects = object->effects_58;
    Trail *glow;
    Tip *tip;
    Vec3 start;
    Vec3 end;
    float width;

    Copy(&object->position_30, params->origin_08);
    if (object->retracting_45 == 0) {
        object->progress_70 += 0.3f;
        if (object->progress_70 > 1.0f) {
            object->progress_70 = 0.0f;
            object->retracting_45 = 1;
        }
        Copy(&start, &object->position_30);
        Offset(&end, &start, &object->direction_20, params->length_04 * object->progress_70);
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
    width = RandRange(0.1f, 0.3f);
    glow = effects->glow_08;
    glow->width_18 = width;
    glow->width_2C = width;
    tip = effects->tip_0C;
    SetAngle(tip, RandRange(-3.1415927410125732f, 3.1415927410125732f));
    effects->tip_0C->radius_18 = RandRange(0.1f, 0.5f);
    Copy(&effects->tip_0C->position_0C, &object->position_30);
}
