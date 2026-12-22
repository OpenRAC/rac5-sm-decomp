/* RAC5 role
 * Symbol: func_1667B8
 * Name: ClankRamTorso_Update
 * Kind: descriptive
 * Subsystem: Clank / Ram torso
 * Confidence: high
 * Behavior: Per-frame update of the ClankRamTorso object. It lowers the
 *   object's timer and, while the control timer D_0024F950 has no elapsed
 *   time, only refreshes the display state. Otherwise it finishes or continues
 *   the attach phase, fades two effect values, sets the charge gauge from the
 *   ticks and the active flag, steers the torso from the stick and the two
 *   action buttons, tests the driver's contacts and updates the pickup.
 * Evidence: Class callback ClankRamTorso::update. func_1A4788 ticks the
 *   timed attachment, func_0B6F68 drives the gauge, func_0329C8 reads the
 *   stick axes, func_1E4C58 steps the animation and func_1E72C8 updates the
 *   pickup. The original names of the state fields are still unknown.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x1667B8; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x1667B8 */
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

extern Control D_0024F950;
extern char D_002447B8[];
extern float D_00244820[];
extern Animation D_00244810;
extern void func_166ED8(Actor *object, int mode);
extern void func_1D5B78(char *driver);
extern int func_1A4788(Actor *object, void *attachment, AttachmentTimer *timer, float *direction);
extern void func_031D58(RamState *state, Actor *object, void *configuration, float x, float y);
extern void func_031F90(Actor *object, int flag);
extern void func_1F4D08(float *pose, int flag);
extern void func_1F4930(void *update);
extern void func_0B6F68(int mode, unsigned char bits, float limit, float elapsed);
extern char *func_08B148(int mask);
extern void func_0329C8(float *x, float *y);
extern int func_08B220(int mask);
extern void func_1E4C58(Actor *object, float x, float y, int trigger, Animation *animation);
extern int func_1D5BB8(char *driver, Actor *object);
extern int func_1D5C38(char *driver, Actor *object, void (*callback)(Actor *, int), unsigned int effect);
extern void func_1E72C8(void *pickup, Actor *object, char *driver, float level);

static __inline__ void Steer(Actor *object, float x, float y)
{
    func_1E4C58(object, x, y, (func_08B220(0x10) & 0xC000) != 0, &D_00244810);
}

void func_1667B8(Actor *object)
{
    Control *control = &D_0024F950;
    RamLinks *links;
    RamState *state;
    float x;
    float y;

    object->timer -= 1.0f;
    if (control->elapsed == 0.0f) {
        func_031F90(object, 0);
        return;
    }

    links = object->links;
    state = object->state;
    func_1D5B78(links->driver);
    if (object->mode != 0) {
        if (func_1A4788(object, state->attachment, &state->timer, D_00244820)) {
            object->mode = 0;
        } else {
            func_031D58(state, object, D_002447B8, 0.0f, 0.0f);
            func_031F90(object, 0);
            return;
        }
    } else {
        state->timer.delay -= 1.0f;
    }

    func_1F4D08(&state->pose, 1);
    func_1F4930(state->update);
    if (state->active) {
        func_0B6F68(1, 0x5A, D_00244810.extend, state->ticks);
    } else {
        unsigned short limit = D_00244810.retract;
        func_0B6F68(0, 0x5A, limit, limit - state->ticks);
    }
    func_08B148(0x10);
    func_0329C8(&x, &y);
    Steer(object, x, y);
    func_031F90(object, 0);
    if (control->elapsed < control->duration)
        func_1D5BB8(links->driver, object);
    func_1D5C38(links->driver, object, func_166ED8, state->effect);
    func_1E72C8(state->pickup, object, links->driver, state->level);
}
