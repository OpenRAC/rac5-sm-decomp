/* RAC5 role
 * Symbol: func_16D450
 * Name: ClankRamTorso_Update
 * Kind: descriptive
 * Subsystem: Clank / Ram torso
 * Confidence: high
 * Behavior: Per-frame update of the ClankRamTorso object. It lowers the
 *   object's timer and, while the control timer D_002843D0 has no elapsed
 *   time, only refreshes the display state. Otherwise it finishes or continues
 *   the attach phase, fades two effect values, sets the charge gauge from the
 *   ticks and the active flag, steers the torso from the stick and the two
 *   action buttons, tests the driver's contacts and updates the pickup.
 * Evidence: Class callback ClankRamTorso::update. func_1CB070 ticks the
 *   timed attachment, func_0BC650 drives the gauge, func_035C40 reads the
 *   stick axes, func_20C828 steps the animation and func_20EE98 updates the
 *   pickup. The original names of the state fields are still unknown.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x16D450; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x16D450 */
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
    char pad04[0x84];
    unsigned short ticks;
    unsigned char active;
    char pad8B[5];
    void *attachment;
    char pad94[0xC];
    AttachmentTimer timer;
    char padA8[4];
    char pickup[0x29];
    unsigned char effect;
    char padD6[0x2A];
    char update[0x28];
    float pose;
} RamState;

typedef struct {
    char *driver;
} RamLinks;

typedef struct {
    char pad00[0x45];
    unsigned char mode;
    char pad46[0x0E];
    RamLinks *links;
    RamState *state;
    char pad5C[0x14];
    float timer;
} Actor;

typedef struct {
    char pad00[8];
    unsigned short extend;
    unsigned short retract;
} Animation;

extern Control D_002843D0;
extern char D_00278EC0[];
extern float D_00278F28[];
extern Animation D_00278F18;
extern void func_16DBA0(Actor *object, int mode);
extern void func_1FAAF8(char *driver);
extern int func_1CB070(Actor *object, void *attachment, AttachmentTimer *timer, float *direction);
extern void func_034FD0(RamState *state, Actor *object, void *configuration, float x, float y);
extern void func_035208(Actor *object, int flag);
extern void func_220310(float *pose, int flag);
extern void func_21FF38(void *update);
extern void func_0BC650(int mode, unsigned char bits, float limit, float elapsed);
extern char *func_08FF00(int mask);
extern void func_035C40(float *x, float *y);
extern int func_08FFD8(int mask);
extern void func_20C828(Actor *object, float x, float y, int trigger, Animation *animation);
extern int func_1FAB38(char *driver, Actor *object);
extern int func_1FABB8(char *driver, Actor *object, void (*callback)(Actor *, int), unsigned int effect);
extern void func_20EE98(void *pickup, Actor *object, char *driver, float level);

static __inline__ void Steer(Actor *object, float x, float y)
{
    func_20C828(object, x, y, (func_08FFD8(0x10) & 0xC000) != 0, &D_00278F18);
}

void func_16D450(Actor *object)
{
    Control *control = &D_002843D0;
    RamLinks *links;
    RamState *state;
    float x;
    float y;

    object->timer -= 1.0f;
    if (control->elapsed == 0.0f) {
        func_035208(object, 0);
        return;
    }

    links = object->links;
    state = object->state;
    func_1FAAF8(links->driver);
    if (object->mode != 0) {
        if (func_1CB070(object, state->attachment, &state->timer, D_00278F28)) {
            object->mode = 0;
        } else {
            func_034FD0(state, object, D_00278EC0, 0.0f, 0.0f);
            func_035208(object, 0);
            return;
        }
    } else {
        state->timer.delay -= 1.0f;
    }

    func_220310(&state->pose, 1);
    func_21FF38(state->update);
    if (state->active) {
        func_0BC650(1, 0x5A, D_00278F18.extend, state->ticks);
    } else {
        unsigned short limit = D_00278F18.retract;
        func_0BC650(0, 0x5A, limit, limit - state->ticks);
    }
    func_08FF00(0x10);
    func_035C40(&x, &y);
    Steer(object, x, y);
    func_035208(object, 0);
    if (control->elapsed < control->duration)
        func_1FAB38(links->driver, object);
    func_1FABB8(links->driver, object, func_16DBA0, state->effect);
    func_20EE98(state->pickup, object, links->driver, state->level);
}
