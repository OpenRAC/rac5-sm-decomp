/* RAC5 role
 * Symbol: func_1A5280
 * Name: HandleHitBreakObject
 * Kind: descriptive
 * Subsystem: Level objects / Breakable group
 * Confidence: medium
 * Behavior: Event handler of an object with three attached parts. When the
 *   other object has one fixed class and the object is in state 2, it plays a
 *   sound at its position, emits a burst of 50 particles from an oriented
 *   point there and retires the object and its three parts with func_1A5448.
 *   It always returns zero.
 * Evidence: The class number of the other object is compared with a
 *   constant. func_1A5448 is the accepted function that releases an attached
 *   segment and starts a replacement effect away from a point. The four
 *   direction vectors and the particle preset D_003AECA8 are constant tables.
 *   The name of the class is not known.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1A5280; one complete USA placement
 */

/* LEVEL_02.REL:0x1A5280 */
typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Model {
    char pad_00[0x24];
    unsigned int class_id_24;
} Model;

typedef struct Object Object;

struct Object {
    char pad_00[0x30];
    Vec3 position_30;
    char pad_3C[4];
    Model *model_40;
    char pad_44;
    unsigned char state_45;
    char pad_46[0x54 - 0x46];
    Object **parts_54;
};

typedef struct Effect {
    Vec3 axis_00[3];
    Vec3 position_24;
    float spread_30;
    float offset_34;
    float scale_38;
    const void *preset_3C;
    Vec3 acceleration_40;
} Effect;

typedef struct GDE_Sound GDE_Sound;

typedef struct SND_Positional SND_Positional;

extern GDE_Sound *D_0021D630;
extern unsigned int D_00208C38;
extern int D_0021D62C;
extern const Vec3 D_0022CDF8;
extern const Vec3 D_0022CE08;
extern const Vec3 D_0022CE18;
extern const Vec3 D_0022CE28;
extern const char D_003AECA8[];
extern int SND_PlayPositionalSound(GDE_Sound *sound, const Vec3 *position, float volume, SND_Positional **handle, unsigned int flags) __asm__("SND_PlayPositionalSound__FP9GDE_SoundPC4VEC3fPP14SND_PositionalUi");
extern void func_108898(int id, const Effect *effect, int count, float start, float end);
extern void func_1A5448(Object *object, const Vec3 *from);

static __inline__ void Copy(Vec3 *out, const Vec3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Negate(Vec3 *out, const Vec3 *in)
{
    out->x = -in->x;
    out->y = -in->y;
    out->z = -in->z;
}

int func_1A5280(Object *object, int event, int value, const Vec3 *from, int flags, Object *other)
{
    Object **parts = object->parts_54;
    Effect effect;
    unsigned int i;

    if (other != 0 && other->model_40->class_id_24 == 0xF44DD93F && object->state_45 == 2) {
        int center = (int)&object->position_30;

        SND_PlayPositionalSound(D_0021D630, (const Vec3 *)center, 0.0f, 0, D_00208C38);
        Negate(&effect.axis_00[2], &D_0022CE18);
        Copy(&effect.axis_00[0], &D_0022CE28);
        Copy(&effect.axis_00[1], &D_0022CE08);
        Copy(&effect.position_24, &object->position_30);
        effect.spread_30 = 0.7f;
        effect.scale_38 = 2.5f;
        effect.offset_34 = 0.0f;
        effect.preset_3C = D_003AECA8;
        Copy(&effect.acceleration_40, &D_0022CDF8);
        func_108898(D_0021D62C, &effect, 50, 0.0f, 0.0f);
        func_1A5448(object, from);
        for (i = 0; i < 3; i++)
            func_1A5448(parts[i], from);
    }
    return 0;
}
