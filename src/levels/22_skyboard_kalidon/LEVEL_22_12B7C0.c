/* RAC5 role
 * Symbol: func_12B7C0
 * Name: Lvl3FluidBubble_Update
 * Kind: descriptive
 * Subsystem: Kalidon / Fluid bubble
 * Confidence: high
 * Behavior: Three-state update of a fluid bubble. State 0 grows the size by
 *   1/30 per call, copies it to the three scale fields and enters state 1
 *   above 2.0. State 1 raises the object by 2.0 and calls func_12B9C0; when
 *   the bubble has popped it plays the sound D_0016683C and calls func_06F170,
 *   otherwise it hides the object, undoes the step and starts a timer with a
 *   random spread. State 2 counts the timer down and restarts the growth when
 *   it reaches the base value.
 * Evidence: Class callback Lvl3FluidBubble::update. func_0733A8 starts a
 *   positional sound and func_06F170 tears down an active object. Reading the
 *   byte at 4 of the bubble record as a popped flag is inferred from the two
 *   branches.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x12B7C0; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x12B7C0 */
typedef struct {
    float base;
    float delay;
    float spread;
} Settings;

typedef struct {
    float size;
    unsigned char popped;
} Bubble;

typedef struct {
    char pad00[0x14];
    float ratios[4];
} Sound;

typedef struct {
    float scaleX;
    char pad04[0x10];
    float scaleY;
    char pad18[0x10];
    float scaleZ;
    char pad2C[8];
    float height;
    char pad38[0xD];
    unsigned char state;
    char pad46[0xE];
    Settings *settings;
    Bubble *bubble;
    char pad5C[8];
    int flags;
    char pad68[8];
    float timer;
    char pad74[5];
    unsigned char alpha;
} Object;

extern Sound *D_0016683C;

extern int rand(void);
extern void func_12B9C0(Object *object);
extern void func_0733A8(Object *object, Sound *sound, void **handle, int loop, int c4, int b1, int priority, int b0, float ratio0, float ratio1, float ratio2, float ratio3);
extern void func_06F170(Object *object, int notify);

static __inline__ void PlaySound(Object *object, Sound *sound)
{
    if (sound != 0) {
        func_0733A8(object, sound, 0, 0, 0, 0, 0, 1, sound->ratios[0], sound->ratios[1], sound->ratios[2], sound->ratios[3]);
    }
}

static __inline__ float RandomRange(float low, float high)
{
    float range = high - low;

    return low + range * ((float)rand() * 4.656612873077393e-10f);
}

static __inline__ void SetScale(Object *object, Bubble *bubble)
{
    object->scaleX = bubble->size;
    object->scaleY = bubble->size;
    object->scaleZ = bubble->size;
}

void func_12B7C0(Object *object)
{
    Settings *settings = object->settings;
    Bubble *bubble = object->bubble;

    if (object->state == 0) {
        bubble->size += 0.033333335f;
        SetScale(object, bubble);
        object->alpha += 0xFB;
        if (bubble->size > 2.0f) {
            bubble->size = 0.0f;
            object->state = 1;
        }
    } else if (object->state == 1) {
        object->height += 2.0f;
        func_12B9C0(object);
        if (bubble->popped != 0) {
            PlaySound(object, D_0016683C);
            func_06F170(object, 1);
        } else {
            object->state = 2;
            object->flags |= 0x20;
            object->height -= 2.0f;
            object->timer = settings->delay + RandomRange(settings->spread, -settings->spread) + settings->base;
        }
    } else if (object->state == 2) {
        object->timer -= 0.033333335f;
        if (object->timer <= settings->base) {
            object->flags &= ~0x20;
            bubble->size = 0.0f;
            object->state = 0;
            SetScale(object, bubble);
        }
    }
}
