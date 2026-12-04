/* USA LEVEL_16.REL:0x150228. Records flag contact and queues its team cue. */
struct ContactObject;

struct ContactState {
    struct ContactObject *player;
    int team;
};

struct ContactObject {
    char pad00[0x45];
    unsigned char contacted;
    char pad46[0x12];
    struct ContactState *state;
};

extern void func_038228(char *object, int value);
extern void func_117290(char *object);
extern void func_0A7F48(int index, const char *previous, int cue);
extern const char D_001D3F38[];
extern const char D_001D3F50[];

void func_150228(struct ContactObject *self, struct ContactObject *player)
{
    struct ContactState *state = self->state;
    int index;

    if (player != 0) {
        func_038228((char *)player, (int)self);
        state->player = player;
        self->contacted = 1;
        func_117290((char *)player);
    }

    for (index = 0; index < 2; ++index) {
        if (state->team == 0)
            func_0A7F48(index, D_001D3F50, 0x699);
        else
            func_0A7F48(index, D_001D3F38, 0x69A);
    }
}
