/* USA ClankSawTorso update callback. The Metalis link has 556 of
 * 572 bytes with 115 differing words from +0. Retry with the retail
 * shared exit and the by-value two-halfword animation argument.
 */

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

extern Control D_0024F950;
extern char D_00244A60[];
extern const float D_00244A90[];
extern Animation D_002383B0;
extern void func_167780(Actor *object, int mode);
extern void func_1D5B78(char *driver);
extern int func_1A4788(Actor *object, void *attachment, AttachmentTimer *timer, const float *direction);
extern void func_031D58(SawState *state, Actor *object, void *configuration, float x, float y);
extern void func_031F90(Actor *object, int flag);
extern void func_1F4D08(float *pose, int flag);
extern void func_1F4930(void *update);
extern void func_0B6F68(int mode, unsigned char bits, float limit, float elapsed);
extern void func_032680(SawState *state, Actor *object, void *configuration);
extern unsigned int func_08B220(int mask);
extern void func_1E58E8(SawState *state, Actor *object, int trigger, Animation animation);
extern int func_1D5BB8(char *driver, Actor *object);
extern int func_1D5C38(char *driver, Actor *object, void (*callback)(Actor *, int), unsigned int effect);
extern void func_1E72C8(void *pickup, Actor *object, char *driver, float level);

void func_167138(Actor *object)
{
    Control *control = &D_0024F950;
    SawLinks *links;
    SawState *state;

    object->timer -= 1.0f;
    if (control->elapsed == 0.0f) {
        func_031F90(object, 0);
        return;
    }

    links = object->links;
    state = object->state;
    func_1D5B78(links->driver);
    if (object->mode != 0) {
        if (func_1A4788(object, state->attachment, &state->timer, D_00244A90)) {
            object->mode = 0;
        } else {
            func_031D58(state, object, D_00244A60, 0.0f, 0.0f);
            func_031F90(object, 0);
            return;
        }
    } else {
        state->timer.delay -= 1.0f;
    }

    func_1F4D08(&state->pose, 1);
    func_1F4930(state->update);
    func_032680(state, object, D_00244A60);
    func_1E58E8(state, object, (func_08B220(0x10) & 0xC000) != 0, D_002383B0);
    func_031F90(object, 0);
    if (state->mode == 3) {
        func_0B6F68(1, 0x5A, D_002383B0.extend, state->ticks);
    } else {
        unsigned short limit = D_002383B0.retract;
        func_0B6F68(0, 0x5A, limit, limit - state->ticks);
    }
    if (control->elapsed < control->duration)
        func_1D5BB8(links->driver, object);
    func_1D5C38(links->driver, object, func_167780, state->effect);
    func_1E72C8(state->pickup, object, links->driver, state->level);
}
