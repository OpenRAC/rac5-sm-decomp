/* Updates the object's two timers and runs the player query when the
   countdown expires. The query result is kept as a byte in private state. */
typedef struct {
    char bytes[0x54];
} Cell;

typedef struct {
    int flags;
    int second;
} PlayerFlags;

typedef struct {
    char pad00[0x40];
    char position[0x94];
    unsigned int status;
    char padD8[0x20];
    int column;
} Player;

typedef struct {
    Player *player;
    float query_position[3];
    int mode;
    float countdown;
    float cooldown;
    float query_output[10];
    unsigned char pad44;
    unsigned char query_result;
} ObjectState;

typedef struct {
    char pad00[0x45];
    unsigned char mode;
    unsigned char triggered;
    char pad47[0x11];
    ObjectState *state;
} Object;

typedef struct {
    char pad00[0x24];
    int mode;
} Session;

extern Cell *func_0220C8(unsigned int row, int column);
extern PlayerFlags func_037C00(Player *player);
extern void func_0363B0(void *player, int enable);
extern short func_037298(Player *player);
extern int func_06FB50(Object *object, int flag);
extern int func_021640(Player *player);
extern char *func_037450(Player *player);
extern int func_05D640(char *player);
extern int func_05DDA0(Object *, char *, int, float *, float *, const float *, int);
extern void func_12B570(Object *, float *);
extern const float D_002E2B48[];
extern Session *D_001A1AB4;

void func_12AFF8(Object *object, float dt)
{
    ObjectState *state = object->state;
    Player *player = state->player;
    PlayerFlags flags;

    func_0220C8(6, player->column);
    flags = func_037C00(player);
    func_0363B0(player, 0);

    if (state->cooldown != 0.0f) {
        short action;

        state->cooldown = state->countdown - dt;
        action = func_037298(player);
        if (state->cooldown <= 0.0f || ((flags.flags & 0x20) &&
            action != 30 && action != 1 && state->cooldown <= 0.05000096559524536f)) {
            state->cooldown = 0.0f;
            object->triggered = 1;
        }
    }

    state->countdown -= dt;
    if (state->countdown < 0.0f)
        state->countdown = 0.0f;

    if (state->mode == 4 && func_06FB50(object, 0))
        object->mode = 0;

    if (state->countdown == 0.0f && func_021640(player) && (flags.flags & 0x20)) {
        char *position = func_037450(player);
        int query_mode = func_05D640((char *)player);

        state->query_result = func_05DDA0(object, position, query_mode,
                                        state->query_position, state->query_output,
                                        D_002E2B48, 0);
        if (state->query_result && (object->mode == 0 || object->mode == 5)) {
            if (D_001A1AB4->mode == 2) {
                if (!(player->status & 0x2200))
                    return;
            } else if (!(player->status & 0x2000)) {
                return;
            }
            func_12B570(object, state->query_position);
        }
    }
}

/* USA LEVEL_16 links 564 of 568 bytes with pinned.
   130 differing words, first at +0x0.
   Review the seventh selector's role in 05E498 and recover the aggregate
   return and query live ranges. LEVEL_01:1462A0 uses a different timer
   literal at +0xC4. */
