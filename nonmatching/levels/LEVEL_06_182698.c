/* USA LEVEL_06.REL [0x182698, 0x18275C). */
typedef struct Actor Actor;

typedef struct {
    char pad_00[0x35];
    unsigned char attempts;
    char pad_36;
    unsigned char ticks;
    char pad_38[0x7C];
    int word_B4;
} ActorState;

typedef struct {
    char pad_00[0x30];
    float step;
} ActorData;

struct Actor {
    char pad_00[0x45];
    unsigned char state;
    char pad_46[0xE];
    ActorState *state_data;
    ActorData *data;
};

typedef struct {
    char pad_00[0x102];
    short mode;
    char pad_104[0x868];
    float weight;
} SceneState;

extern Actor *D_001F7754;
extern SceneState D_00221EC0;

extern void func_0B1C28(float weight);
extern void func_0B1BA8(int duration);
extern void func_1816C0(Actor *actor, unsigned char state);

/* The class slot supplies the event arguments. This override uses its
 * latched actor and returns the event result to the dispatcher.
 */
int func_182698(void *recipient, float magnitude, int event, int flags,
                const float *position, const float *direction, void *source)
{
    Actor *actor = D_001F7754;

    if (actor != 0) {
        SceneState *scene = &D_00221EC0;
        unsigned char state = actor->state;
        ActorState *state_data = actor->state_data;
        ActorData *data = actor->data;

        if (state == 5 || state_data->ticks < 10)
            return 1;

        state_data->ticks = 0;
        if (++state_data->attempts < 7) {
            scene->weight -= data->step;
            func_0B1C28(scene->weight);
            func_0B1BA8(90);
            state_data->word_B4 = 0;
            scene->mode = 39;
            return 2;
        }
    }

    func_1816C0(D_001F7754, 6);
    return 3;
}
