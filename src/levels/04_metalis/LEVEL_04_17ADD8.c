/* RAC5 role
 * Symbol: func_17ADD8
 * Name: SetEnemyActive
 * Kind: descriptive
 * Subsystem: Moby classes / EnemyElectroTorso
 * Confidence: medium
 * Behavior: Activation hook of the enemy. With a nonzero flag it runs the
 *   shared enemy setup with the settings D_0023A5A8 and spawns the linked part
 *   named by the configuration; when no part can be created it destroys the
 *   enemy. With zero it releases the shared state, the attached effect and
 *   sound, the motion record and the linked part.
 * Evidence: func_17B010 creates an object from the set with class id
 *   0x6ECFA8DB and its result is stored at 0xD4, the same field that the class
 *   update hides and shows as its part. func_07FAE8 and func_07FC48 are the
 *   object destroy routines, func_083F98 releases a record. Which effect and
 *   sound are attached is not named.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x17ADD8; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x17ADD8 */
typedef struct Object Object;

typedef struct Config {
    char pad_00[4];
    int part_kind;
} Config;

typedef struct Attachment {
    int kind;
    Object *effect;
    char *sound;
} Attachment;

typedef struct State {
    char pad_00[0xD4];
    Object *part;
    char pad_D8[0xEC - 0xD8];
    Attachment attachment;
    char motion[1];
} State;

struct Object {
    char pad_00[0x54];
    Config *config;
    State *state;
    char pad_5C[8];
    int flags;
};

struct S1E7138;
struct Obj;
extern char D_0023A5A8[];
extern void func_07FAE8(Object *object, int notify);
extern void func_07FC48(Object *object);
extern void func_083F98(char *record);
extern void func_1E14D0(struct Obj *state);
extern void func_1E2958(void *state, char *object, void *settings);
extern void func_1E7138(struct S1E7138 *motion);
extern Object *func_17B010(Object *reference, int kind);

static inline void ReleaseAttachment(Attachment *attachment)
{
    if (attachment->effect) {
        func_07FAE8(attachment->effect, 1);
        attachment->effect = 0;
    }
    if (attachment->sound) {
        func_083F98(attachment->sound);
        attachment->sound = 0;
    }
}

void func_17ADD8(Object *object, int active)
{
    Config *config = object->config;
    State *state = object->state;

    if (!active) {
        func_1E14D0((struct Obj *)state);
        ReleaseAttachment(&state->attachment);
        func_1E7138((struct S1E7138 *)state->motion);
        if (state->part) {
            Object *part = state->part;

            func_07FAE8(part, 1);
            if (part->flags & 6)
                func_07FC48(part);
            state->part = 0;
        }
    } else {
        func_1E2958(state, (char *)object, D_0023A5A8);
        state->part = func_17B010(object, config->part_kind);
        if (!state->part)
            func_07FAE8(object, 1);
    }
}
