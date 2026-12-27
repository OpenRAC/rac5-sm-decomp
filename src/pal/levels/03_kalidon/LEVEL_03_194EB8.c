/* RAC5 role
 * Symbol: func_194EB8
 * Name: UpdateOscillatingParts
 * Kind: descriptive
 * Subsystem: Animation / Attached parts
 * Confidence: high
 * Behavior: Inside the trigger, rotates the matrix and advances the cycle by 0.08.
 *   Moves one part vertically and the other sideways, reversing the latter by
 *   orientation. Manages two positional sounds when enabled.
 * Evidence: Both offsets use the same sine with factors 0.05 and 0.2. Leaving the
 *   volume stops existing voices.
 * Scope: SCES_550.19, LEVEL_03.REL + 0x1963B8
 */
typedef struct Voice Voice;
typedef struct Matrix3 {
    float elements[9];
} Matrix3;


typedef struct Sound {
    char pad00[0x14];
    float ratios[4];
} Sound;

typedef struct Object Object;
typedef struct Parameters {
    Object *target;
    float *matrix;
    Object *vertical_part;
    Object *side_part;
    Voice *secondary;
    Voice *primary;
} Parameters;

struct Object {
    char pad00[8];
    float direction;
    char pad0C[0x28];
    float pos_y, pos_z;
    char pad3C[0x18];
    Parameters *parameters;
    char pad58[0x0C];
    unsigned int flags;
    char pad68[8];
    float cycle;
};

extern Sound *D_221448, *D_22144C;
extern void func_01A0B0(float *);
struct TriggerVolume;
extern int func_084588(const struct TriggerVolume *volume, const float *point);
extern void func_080918(char *);
extern void func_122400(Matrix3 *, float);
/* Local entry for VEC_MultiplyMatrix4By3. */
extern void func_123BD8(float *, float *, float *);
extern float sinf(float);
struct Obj;
extern void func_0807B0(struct Obj *, int, Voice **, int, int, int, unsigned char, int,
                        float, float, float, float);

static __inline__ void start_sound(Object *object, Sound *sound, Voice **handle)
{
    if (sound != 0) {
        func_0807B0((struct Obj *)object, (int)sound, handle, 0, 0, 0, 0, 1,
                    sound->ratios[0], sound->ratios[1], sound->ratios[2], sound->ratios[3]);
    }
}

void func_194EB8(Object *object)
{
    Parameters *parameters = object->parameters;
    float probe[4];
    Matrix3 rotation;
    float displacement;
    Object *side;

    func_01A0B0(probe);
    if (!func_084588((const struct TriggerVolume *)parameters->target, probe)) {
        if (object->flags & 0x200000) {
            if (parameters->primary)
                func_080918((char *)parameters->primary);
            if (parameters->secondary)
                func_080918((char *)parameters->secondary);
        }
        return;
    }

    func_122400(&rotation, 0.012f);
    func_123BD8(parameters->matrix, parameters->matrix, rotation.elements);
    object->cycle += (2.0f / 25.0f);
    if (object->cycle >= 1.0f)
        object->cycle = 0.0f;
    displacement = sinf(object->cycle * 6.2831855f) * 0.05f;
    parameters->vertical_part->pos_y -= displacement;
    displacement = sinf(object->cycle * 6.2831855f) * 0.2f;
    side = parameters->side_part;
    if (side->direction < 0.0f)
        displacement = -displacement;
    side->pos_z -= displacement;

    if (object->flags & 0x200000) {
        if (!parameters->primary)
            start_sound(object, D_221448, &parameters->primary);
        if (!parameters->secondary)
            start_sound(object, D_22144C, &parameters->secondary);
    }
}
