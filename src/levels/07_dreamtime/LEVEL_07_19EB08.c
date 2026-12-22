/* RAC5 role
 * Symbol: func_19EB08
 * Name: EmitPointTableParticles
 * Kind: descriptive
 * Subsystem: Particles / Emission
 * Confidence: high
 * Behavior: Transforms each of the 21 local points of the table D_00239BB0
 *   with the object's axes and position and calls func_1034E0 there with a
 *   count of 3. All other fields of the emission record are fixed before the
 *   loop.
 * Evidence: The record layout and the handle argument D_003AC7A0 match the
 *   other particle emission calls of the level. The meaning of the four fixed
 *   values and of the preset D_003AC768 is unknown.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x19EB08; one complete USA placement
 */

/* LEVEL_07.REL:0x19EB08 */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Object {
    Vec3 right_00;
    float pad_0C;
    Vec3 up_10;
    float pad_1C;
    Vec3 forward_20;
    float pad_2C;
    Vec3 position_30;
} Object;

typedef struct Emission {
    Vec3 position_00;
    float value_0C;
    float value_10;
    float value_14;
    float value_18;
    char *preset_1C;
} Emission;

typedef struct EffectHandle {
    int id;
} EffectHandle;

extern Vec3 D_00239BB0[21];
extern char D_003AC768[];
extern EffectHandle D_003AC7A0;
extern void func_1034E0(int effect, Emission *emission, int count, float start, float end);

static __inline__ void AddScaled(Vec3 *out, Vec3 *a, Vec3 *b, float k)
{
    out->x = a->x + b->x * k;
    out->y = a->y + b->y * k;
    out->z = a->z + b->z * k;
}

static __inline__ void LocalToWorld(Vec3 *out, Object *object, float x, float y, float z)
{
    AddScaled(out, &object->position_30, &object->right_00, x);
    AddScaled(out, out, &object->up_10, y);
    AddScaled(out, out, &object->forward_20, z);
}

void func_19EB08(Object *object)
{
    Emission emission;
    Vec3 *position = &emission.position_00;
    unsigned int i;

    emission.value_10 = 1.0f;
    emission.value_0C = 0.1f;
    emission.value_18 = 1.0f;
    emission.value_14 = -1.0f;
    emission.preset_1C = D_003AC768;
    for (i = 0; i < 21; i++) {
        float x = D_00239BB0[i].x;
        float y = D_00239BB0[i].y;
        float z = D_00239BB0[i].z;

        LocalToWorld(position, object, x, y, z);
        func_1034E0(D_003AC7A0.id, &emission, 3, 0.0f, 0.0f);
    }
}
