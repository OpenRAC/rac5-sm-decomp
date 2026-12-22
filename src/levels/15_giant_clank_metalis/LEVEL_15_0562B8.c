/* RAC5 role
 * Symbol: func_0562B8
 * Name: ConsumeEffectState
 * Kind: inferred
 * Subsystem: Hero / Effects
 * Confidence: medium
 * Behavior: Consumes a pending effect state: starts the matching animation
 *   and sets the effect position or speed.
 * Evidence: Its case table has 6 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x0562B8, LEVEL_21.REL + 0x0562B8; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x0562B8 */
typedef struct AnimationObject AnimationObject;

typedef struct {
    unsigned char unknown_00[0x20];
    float x;
    unsigned char unknown_24[4];
    float z;
    unsigned char unknown_2c[0xdc];
    unsigned short state;
    unsigned char unknown_10a[0x262];
    unsigned int animation;
    unsigned char unknown_370[0x22c];
    AnimationObject *animation_object;
} Actor;

typedef struct {
    unsigned char unknown_00[0x2c];
    float x;
    float height;
    float z;
    float vertical_speed;
    float scale;
    float target_height;
    unsigned int pending;
} Effect;

extern Effect D_1812E0;
extern void func_061910(AnimationObject *object, float blend, unsigned int index);
extern void func_0619E8(AnimationObject *object, unsigned int index, float blend, int restart, int enable, float offset);

void func_0562B8(void *record)
{
    Actor *actor = record;

    if (D_1812E0.pending == 0)
        return;

    switch (D_1812E0.pending) {
    case 2:
        actor->animation = 0x32;
        func_061910(actor->animation_object, 0.0f, 0x32);
        D_1812E0.x = D_1812E0.scale * actor->x;
        D_1812E0.z = D_1812E0.scale * actor->z;
        D_1812E0.height = D_1812E0.target_height;
        break;
    case 3:
        break;
    case 4:
        actor->animation = 0x33;
        func_0619E8(actor->animation_object, 0x33, 0.1f, 0, 1, 0.0f);
        break;
    case 5:
        actor->animation = 0x34;
        func_0619E8(actor->animation_object, 0x34, 0.1f, 0, 1, 0.0f);
        break;
    case 6:
        D_1812E0.height = 0.0f;
        D_1812E0.vertical_speed = 0.0f;
        actor->animation = 0x35;
        func_0619E8(actor->animation_object, 0x35, 0.1f, 0, 1, 0.0f);
        break;
    case 7:
        actor->animation = 0x36;
        func_0619E8(actor->animation_object, 0x36, 0.1f, 0, 1, 0.0f);
        break;
    }

    actor->state = (unsigned short)D_1812E0.pending;
    D_1812E0.pending = 0;
}
