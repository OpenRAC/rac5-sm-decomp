/* RAC5 role
 * Symbol: func_167378
 * Name: ClankSawTorsoHandleHit
 * Kind: descriptive
 * Subsystem: Actors / Clank saw torso
 * Confidence: medium
 * Behavior: Message handler of the saw torso. Message 4 tries to attach the
 *   torso: it returns 2 and sets the mode, or 0. Other messages are ignored
 *   while the object's timer runs, unless the second value is 3; otherwise it
 *   ends the attachment, returns 0 when the hit record absorbs the hit, and
 *   subtracts the amount from the round time. At zero the torso detaches, its
 *   parts and sound are released and the enemy version of the torso is
 *   created; the time is also capped at its maximum. A positive amount
 *   restarts the 15 frame timer and plays two hit reactions. It returns 2.
 * Evidence: The body follows the update callback of the class ClankSawTorso
 *   and uses its state offsets. func_1A44F0 and func_1A4428 start and end a
 *   timed attachment, func_1E7080 tests the hit record, and func_1D7A28
 *   receives 0x5A59F5CB, the class id of EnemySawTorso. The message values are
 *   not named anywhere.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x167378; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x167378 */
typedef struct Object Object;

typedef struct {
    float delay;
    void *transform;
    void *sound;
} AttachmentTimer;

typedef struct {
    char pad00[0x40];
    Object *attachment;
    char pad44[0x0C];
    AttachmentTimer timer;
    char hits[0x54];
    char update[0x28];
    char pose[4];
} SawState;

typedef struct {
    char pad00[0xDC];
    void *callback;
} Skeleton;

typedef struct {
    int driver;
} SawLinks;

struct Object {
    char pad00[0x45];
    unsigned char mode;
    char pad46[2];
    Skeleton *skeleton;
    char pad4C[8];
    SawLinks *links;
    SawState *state;
    char pad5C[8];
    int flags;
    char pad68[8];
    float timer;
};

typedef struct {
    char pad000[0x96C];
    float elapsed;
    float duration;
} Control;

extern const float D_00244A90[];
extern Control D_0024F950;

extern int func_1A44F0(Object *object, AttachmentTimer *timer, const float *direction);
extern void func_1A4428(Object *object, Object *attachment, AttachmentTimer *timer);
extern int func_1E7080(char *hits, Object *object, float amount, int message, int value1, int value2, int value3, Object *source);
extern void func_1D4E30(int driver, Object *object);
extern void func_07FAE8(Object *object, int notify);
extern void func_085B68(Object *object);
extern void func_1D7A28(Object *object, int driver, SawState *state, int key);
extern void func_1F4C80(char *pose, Object *object, Object *source, int unused);
extern void func_1F46A8(char *update, Object *object, Object *source);
extern void func_1D6420(void);

int func_167378(Object *object, float amount, int message, int value1, int value2, int value3, Object *source)
{
    SawLinks *links = object->links;
    SawState *state = object->state;

    if (message == 4) {
        if (!func_1A44F0(object, &state->timer, D_00244A90))
            return 0;
        object->mode = 1;
        return 2;
    }
    if (object->timer <= 0.0f || value1 == 3) {
        if (object->mode != 0) {
            func_1A4428(object, state->attachment, &state->timer);
            object->mode = 0;
        }
        if (func_1E7080(state->hits, object, amount, message, value1, value2, value3, source))
            return 0;
        D_0024F950.elapsed -= amount;
        if (D_0024F950.elapsed <= 0.0f) {
            D_0024F950.elapsed = 0.0f;
            func_1D4E30(links->driver, object);
            object->flags = (object->flags & ~0x10) | 0x20;
            func_07FAE8(state->attachment, 1);
            func_085B68(object);
            state->attachment = 0;
            func_1D7A28(object, links->driver, state, 0x5A59F5CB);
            object->skeleton->callback = 0;
        } else if (D_0024F950.duration < D_0024F950.elapsed) {
            D_0024F950.elapsed = D_0024F950.duration;
        }
        if (amount > 0.0f)
            object->timer = 15.0f;
    }
    if (amount > 0.0f) {
        func_1F4C80(state->pose, object, source, 1);
        func_1F46A8(state->update, object, source);
        func_1D6420();
    }
    return 2;
}
