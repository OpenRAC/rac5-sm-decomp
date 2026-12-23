/* RAC5 role
 * Symbol: func_16E348
 * Name: SetClankSawTorsoActive
 * Kind: descriptive
 * Subsystem: Giant Clank / ClankSawTorso
 * Confidence: medium
 * Behavior: Turns the saw torso on or off. On: installs func_16E2B0 and
 *   func_16E268 as the two callbacks of the object's model, starts the draw
 *   blend at 20 and stores the attachment that func_035A78 creates. Off:
 *   deactivates the attachment, stops its fade, restores the engine value 2
 *   and releases the saw's effect, its sound and its second voice.
 * Evidence: The function lies among the ClankSawTorso class slots (activate
 *   at LEVEL_04:0x166FC8, update at LEVEL_04:0x167138), and the release steps
 *   are those of its deactivate slot at LEVEL_04:0x1670C0. The meaning of the
 *   value passed to func_08FE38 is not established.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x16E348; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x16E348 */
struct S1E7138;

struct Saw {
    int pad0;
    char *effect;
    char *sound;
};

struct State {
    char pad00[0x40];
    int attachment;
    char pad44[0x50 - 0x44];
    struct Saw saw;
    char voice[4];
};

struct Object;

struct Model {
    char pad00[0xDC];
    void (*update)(struct Object *object);
    void (*finish)(struct Object *object);
};

struct Object {
    char pad00[0x48];
    struct Model *model;
    char pad4C[0x58 - 0x4C];
    struct State *state;
    char pad5C[8];
    int flags;
};

extern void func_16E2B0(struct Object *object);
extern void func_16E268(struct Object *object);
extern void func_035A30(void *object, float value);
extern int func_035A78(int object);
extern void func_0845F8(void *object, int notify);
extern void func_084758(char *object);
extern void func_08FE38(int value);
extern void func_088AA8(char *record);
extern void func_20ED08(struct S1E7138 *voice);

static __inline__ void ReleaseSaw(struct Saw *saw)
{
    if (saw->effect != 0) {
        func_0845F8(saw->effect, 1);
        saw->effect = 0;
    }
    if (saw->sound != 0) {
        func_088AA8(saw->sound);
        saw->sound = 0;
    }
}

void func_16E348(struct Object *object, int on)
{
    struct State *state = object->state;

    if (on) {
        object->model->update = func_16E2B0;
        object->model->finish = func_16E268;
        func_035A30(object, 20.0f);
        state->attachment = func_035A78((int)object);
    } else {
        struct Object *attachment = (struct Object *)state->attachment;

        func_0845F8(attachment, 1);
        if (attachment->flags & 6)
            func_084758((char *)attachment);
        func_08FE38(2);
        ReleaseSaw(&state->saw);
        func_20ED08((struct S1E7138 *)state->voice);
    }
}
