/* RAC5 role
 * Symbol: func_16DE00
 * Name: ClankSawTorsoUpdate
 * Kind: descriptive
 * Subsystem: Actors / Clank saw torso
 * Confidence: high
 * Behavior: Per-frame update callback of the saw torso class. It counts the
 *   object's timer down and, while the round clock is zero, only refreshes the
 *   object. While the object is attached it runs func_1CB070 on the attachment
 *   and stays in place until that call succeeds; afterwards it counts the
 *   attachment delay down. It then steps the pose, the motion and the saw
 *   animation from button bits 0xC000, reports the animation progress to the
 *   gauge, and updates the arrival, target and pickup helpers.
 * Evidence: The class table names this slot ClankSawTorso::update.
 *   func_20D4B8 is an accepted three-state animation step that receives the
 *   pair D_00268D28, and func_0BC650 receives the saw's tick counter with the
 *   same limits. The names of the remaining state fields are inferred.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x16DE00; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x16DE00 */
typedef struct {
    char pad00[0x96C];
    float elapsed;
    float duration;
} Control;

typedef struct {
    float delay;
    void *transform;
} AttachmentTimer;

typedef struct {
    float level;
    char pad04[0x38];
    unsigned short ticks;
    unsigned char mode;
    char pad3F;
    void *attachment;
    char pad44[0x0C];
    AttachmentTimer timer;
    char pad58[4];
    char pickup[0x29];
    unsigned char effect;
    char pad86[0x2A];
    char update[0x28];
    float pose;
} SawState;

typedef struct {
    char *driver;
} SawLinks;

typedef struct {
    char pad00[0x45];
    unsigned char mode;
    char pad46[0x0E];
    SawLinks *links;
    SawState *state;
    char pad5C[0x14];
    float timer;
} Actor;

typedef struct {
    unsigned short extend;
    unsigned short retract;
} Animation;

extern Control D_002843D0;
extern char D_00279168[];
extern const float D_00279198[];
extern Animation D_00268D28;
extern void func_16E448(Actor *object, int mode);
extern void func_1FAAF8(char *driver);
extern int func_1CB070(Actor *object, void *attachment, AttachmentTimer *timer, const float *direction);
extern void func_034FD0(SawState *state, Actor *object, void *configuration, float x, float y);
extern void func_035208(Actor *object, int flag);
extern void func_220310(float *pose, int flag);
extern void func_21FF38(void *update);
extern void func_0BC650(int mode, unsigned char bits, float limit, float elapsed);
extern void func_0358F8(SawState *state, Actor *object, void *configuration);
extern int func_08FFD8(int mask);
extern void func_20D4B8(SawState *state, Actor *object, int trigger, Animation animation);
extern int func_1FAB38(char *driver, Actor *object);
extern int func_1FABB8(char *driver, Actor *object, void (*callback)(Actor *, int), unsigned int effect);
extern void func_20EE98(void *pickup, Actor *object, char *driver, float level);

static __inline__ void StepAnimation(SawState *state, Actor *object, int trigger, Animation animation)
{
    func_20D4B8(state, object, trigger, animation);
}

void func_16DE00(Actor *object)
{
    Control *control = &D_002843D0;
    SawLinks *links;
    SawState *state;

    object->timer -= 1.0f;
    if (control->elapsed == 0.0f) {
        func_035208(object, 0);
        return;
    }

    links = object->links;
    state = object->state;
    func_1FAAF8(links->driver);
    if (object->mode != 0) {
        if (func_1CB070(object, state->attachment, &state->timer, D_00279198)) {
            object->mode = 0;
        } else {
            func_034FD0(state, object, D_00279168, 0.0f, 0.0f);
            func_035208(object, 0);
            return;
        }
    } else {
        state->timer.delay -= 1.0f;
    }

    func_220310(&state->pose, 1);
    func_21FF38(state->update);
    func_0358F8(state, object, D_00279168);
    StepAnimation(state, object, (func_08FFD8(0x10) & 0xC000) != 0, D_00268D28);
    func_035208(object, 0);
    if (state->mode == 3) {
        func_0BC650(1, 0x5A, D_00268D28.extend, state->ticks);
    } else {
        unsigned short limit = D_00268D28.retract;
        func_0BC650(0, 0x5A, limit, limit - state->ticks);
    }
    if (control->elapsed < control->duration)
        func_1FAB38(links->driver, object);
    func_1FABB8(links->driver, object, func_16E448, state->effect);
    func_20EE98(state->pickup, object, links->driver, state->level);
}
