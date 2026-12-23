/* RAC5 role
 * Symbol: func_167680
 * Name: SetClankSawTorsoActive
 * Kind: descriptive
 * Subsystem: Giant Clank / ClankSawTorso
 * Confidence: medium
 * Behavior: Turns the saw torso on or off. On: installs func_1675E8 and
 *   func_1675A0 as the two callbacks of the object's model, starts the draw
 *   blend at 20 and stores the attachment that func_032800 creates. Off:
 *   deactivates the attachment, stops its fade, restores the engine value 2
 *   and releases the saw's effect, its sound and its second voice.
 * Evidence: The function lies among the ClankSawTorso class slots (activate
 *   at LEVEL_04:0x166FC8, update at LEVEL_04:0x167138), and the release steps
 *   are those of its deactivate slot at LEVEL_04:0x1670C0. The meaning of the
 *   value passed to func_08B080 is not established.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x167680; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x167680 */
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

extern void func_1675E8(struct Object *object);
extern void func_1675A0(struct Object *object);
extern void func_0327B8(void *object, float value);
extern int func_032800(int object);
extern void func_07FAE8(void *object, int notify);
extern void func_07FC48(char *object);
extern void func_08B080(int value);
extern void func_083F98(char *record);
extern void func_1E7138(struct S1E7138 *voice);

static __inline__ void ReleaseSaw(struct Saw *saw)
{
    if (saw->effect != 0) {
        func_07FAE8(saw->effect, 1);
        saw->effect = 0;
    }
    if (saw->sound != 0) {
        func_083F98(saw->sound);
        saw->sound = 0;
    }
}

void func_167680(struct Object *object, int on)
{
    struct State *state = object->state;

    if (on) {
        object->model->update = func_1675E8;
        object->model->finish = func_1675A0;
        func_0327B8(object, 20.0f);
        state->attachment = func_032800((int)object);
    } else {
        struct Object *attachment = (struct Object *)state->attachment;

        func_07FAE8(attachment, 1);
        if (attachment->flags & 6)
            func_07FC48((char *)attachment);
        func_08B080(2);
        ReleaseSaw(&state->saw);
        func_1E7138((struct S1E7138 *)state->voice);
    }
}
