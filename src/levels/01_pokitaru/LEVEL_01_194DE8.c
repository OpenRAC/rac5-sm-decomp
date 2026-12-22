/* RAC5 role
 * Symbol: func_194DE8
 * Name: StartMootatorEffect
 * Kind: inferred
 * Subsystem: Moby / Mootator
 * Confidence: medium
 * Behavior: Normalizes the object's direction vector, leaving it unchanged
 *   when it is almost zero, and stores the given duration in the motion
 *   record. The rate is the duration divided by a table value chosen by the
 *   record's kind and the gadget's upgrade level, times 0.65. It then passes
 *   the packed word D_00208794, the record's data areas and the direction to
 *   func_1072A0.
 * Evidence: func_024628 is asked for gadget slot 13, and D_00208794 is
 *   prepared by the level setup callback of Mootator. What func_1072A0 draws
 *   or simulates with these areas is still unknown.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x194DE8; 16 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x194DE8 */
typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct Holder {
    char pad_00[0xF8];
    int player_F8;
} Holder;

typedef struct Gadget {
    char pad_00[0x3C];
    int level_3C;
} Gadget;

typedef struct Motion {
    Holder *holder_00;
    char pad_04[0x10 - 0x04];
    char work_10[0x30];
    char context_40[0xC];
    unsigned char kind_4C;
    char pad_4D[3];
    char state_50[4];
    float rate_54;
    float duration_58;
} Motion;

typedef struct Object {
    char pad_00[0x20];
    Vec3 direction_20;
    char pad_2C[0x58 - 0x2C];
    Motion *motion_58;
} Object;

extern float D_002248A8[][8];
extern unsigned int D_00208794[1];
extern float sqrtf(float x);
extern int func_024628(int slot, int player);
extern void func_1072A0(unsigned int flags, void *work, void *context, int mode, void *state, Vec3 *direction);

static __inline__ void Normalize(Vec3 *out, Vec3 *in)
{
    float squared = in->x * in->x + in->y * in->y + in->z * in->z;

    if (squared < 2.3841858e-07f) {
        out->x = in->x;
        out->y = in->y;
        out->z = in->z;
    } else {
        float scale = 1.0f / sqrtf(squared);

        out->x = scale * in->x;
        out->y = scale * in->y;
        out->z = scale * in->z;
    }
}

void func_194DE8(Object *object, int mode, float duration)
{
    Motion *motion = object->motion_58;
    Gadget *gadget = (Gadget *)func_024628(13, motion->holder_00->player_F8);
    Vec3 direction;

    Normalize(&direction, &object->direction_20);
    motion->duration_58 = duration;
    motion->rate_54 = duration / D_002248A8[motion->kind_4C][gadget->level_3C] * 0.65f;
    func_1072A0(D_00208794[0], motion->work_10, motion->context_40, mode, motion->state_50, &direction);
}
