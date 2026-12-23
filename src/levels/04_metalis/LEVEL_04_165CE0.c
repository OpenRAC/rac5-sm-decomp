/* RAC5 role
 * Symbol: func_165CE0
 * Name: ClankElectroTorsoHandleHit
 * Kind: descriptive
 * Subsystem: Actors / Clank electro torso
 * Confidence: medium
 * Behavior: Message handler of the electro torso. Message 4 tries to attach
 *   the torso: it returns 2 and sets the mode, or 0. Other messages are
 *   ignored while the object's timer runs, unless the second value is 3;
 *   otherwise it ends the attachment, returns 0 when the hit record absorbs
 *   the hit, and subtracts the amount from the round time. At zero the torso
 *   and its linked object are released, the enemy version of the torso is
 *   created and four effect slots are cleared; the time is also capped at its
 *   maximum. A positive amount restarts the 15 frame timer and plays two hit
 *   reactions. It returns 0.
 * Evidence: The body lies between the update and level_setup callbacks of
 *   the class ClankElectroTorso. func_1D7A28 receives 0x89C48B8C, the class id
 *   of EnemyElectroTorso, func_1E28E0 clears the effect slots and func_07FC48
 *   lowers a use counter of the linked object. The message values are not
 *   named anywhere.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x165CE0; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x165CE0 */
typedef struct Object Object;

typedef struct {
    float delay;
    void *transform;
    void *sound;
} AttachmentTimer;

typedef struct {
    char pad000[0xD4];
    Object *attachment;
    char pad0D8[0x10];
    AttachmentTimer timer;
    char pad0F4[0x28];
    char hits[0x54];
    char update[0x28];
    char pose[4];
} TorsoState;

typedef struct {
    char pad00[0xDC];
    void *callback;
} Skeleton;

typedef struct {
    int driver;
} TorsoLinks;

struct Object {
    char pad00[0x45];
    unsigned char mode;
    char pad46[2];
    Skeleton *skeleton;
    char pad4C[8];
    TorsoLinks *links;
    TorsoState *state;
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

extern const float D_002444E0[];
extern Control D_0024F950;

extern int func_1A44F0(Object *object, AttachmentTimer *timer, const float *direction);
extern void func_1A4428(Object *object, Object *attachment, AttachmentTimer *timer);
extern int func_1E7080(char *hits, Object *object, float amount, int message, int value1, int value2, int value3, Object *source);
extern void func_1D4E30(int driver, Object *object);
extern void func_07FAE8(Object *object, int notify);
extern void func_085B68(Object *object);
extern void func_1D7A28(Object *object, int driver, TorsoState *state, int key);
extern void func_07FC48(Object *object);
extern void func_1E28E0(TorsoState *state);
extern void func_1F4C80(char *pose, Object *object, Object *source, int unused);
extern void func_1F46A8(char *update, Object *object, Object *source);
extern void func_1D6420(void);

int func_165CE0(Object *object, float amount, int message, int value1, int value2, int value3, Object *source)
{
    TorsoLinks *links = object->links;
    TorsoState *state = object->state;

    if (message == 4) {
        if (!func_1A44F0(object, &state->timer, D_002444E0))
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
            Object *attachment;

            D_0024F950.elapsed = 0.0f;
            func_1D4E30(links->driver, object);
            object->flags = (object->flags & ~0x10) | 0x20;
            attachment = state->attachment;
            func_07FAE8(attachment, 1);
            if (attachment->flags & 6)
                func_07FC48(attachment);
            func_085B68(object);
            state->attachment = 0;
            func_1D7A28(object, links->driver, state, 0x89C48B8C);
            func_1E28E0(state);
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
    return 0;
}
