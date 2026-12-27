/* RAC5 role
 * Symbol: func_17E7A0
 * Name: UpdateLvl09Fan
 * Kind: descriptive
 * Subsystem: Moby / Lvl09Fan
 * Confidence: high
 * Behavior: In mode 0 the fan waits for its activator, then plays a sound,
 *   releases the pool entries of its eight blades, flags its cover and gives
 *   each debris piece a random start speed. In mode 1 it spins up and lets the
 *   debris fall for four seconds, retiring itself when it is below height -23,
 *   and then starts a second sound and enters mode 2. In mode 2 it requests
 *   player action 0x3B while the player is inside the trigger volume and 0x3C
 *   once when he leaves it, and keeps turning the blades.
 * Evidence: The class callback table names this function as
 *   Lvl09Fan::update, func_0810E8 tests the trigger volume against the point
 *   from func_019740, and func_17EB18 rotates the eight blades by the stored
 *   speed. The names of actions 0x3B and 0x3C are still unknown.
 * Scope: SCES_550.19, LEVEL_09.REL + 0x17FBF8
 */

/* LEVEL_09.REL:0x17FBF8 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct Object Object;
typedef struct Voice Voice;

typedef struct Sound {
    char pad_00[0x14];
    float values_14[4];
} Sound;

typedef struct Group {
    Object *members_00[8];
    char pad_20;
    unsigned char count_21;
} Group;

typedef struct FanLinks {
    Object *blades_00[8];
    Object *debris_20;
    Object *cover_24;
    Object *trigger_28;
    Object *activator_2C;
} FanLinks;

typedef struct FanState {
    float speed_00;
    Voice *voice_04;
} FanState;

struct Object {
    char pad_00[0x34];
    float height_34;
    char pad_38[0x45 - 0x38];
    unsigned char mode_45;
    unsigned char released_46;
    char pad_47[0x54 - 0x47];
    union {
        FanLinks *fan;
        Group *group;
    } links_54;
    FanState *state_58;
    char pad_5C[0x64 - 0x5C];
    unsigned int flags_64;
    char pad_68[0x70 - 0x68];
    float timer_70;
};

typedef struct Player {
    char pad_00[0x100];
    short action_100;
    short requested_102;
} Player;

extern Sound *D_001F2484;
extern Sound *D_001F2488;
extern Player D_0021C8C0;
extern int rand(void);
extern void func_07D450(Object *object, Sound *sound, Voice **voice, int loop, int arg4, int arg5, unsigned char priority, int arg7,
                        float value0, float value1, float value2, float value3);
extern void func_081010(Object *object);
extern void func_079108(Object *object, int notify);
extern void func_17EB18(Object *object);
extern char *func_019740(void);
extern int func_0810E8(Object *trigger, char *point);

static __inline__ float RandomRange(float low, float high)
{
    return low + (high - low) * ((float)rand() * 4.656612873077393e-10f);
}

static __inline__ Object *Member(Object *object, unsigned char index)
{
    return object->links_54.group->members_00[index];
}

static __inline__ unsigned char MemberCount(Object *object)
{
    return object->links_54.group->count_21;
}

static __inline__ int IsOn(Object *object)
{
    return object->mode_45 == 1;
}

static __inline__ void SpeedUp(FanState *state)
{
    if (state->speed_00 < (0.10471976548433304f * STEP))
        state->speed_00 += (0.0011111112544313073f * (STEP * STEP));
}

void func_17E7A0(Object *object)
{
    FanLinks *links = object->links_54.fan;
    FanState *state = object->state_58;
    unsigned int i;

    if (object->mode_45 == 0) {
        if (!IsOn(links->activator_2C))
            return;
        if (D_001F2488 != 0)
            func_07D450(object, D_001F2488, 0, 0, 0, 0, 0, 1,
                        D_001F2488->values_14[0], D_001F2488->values_14[1], D_001F2488->values_14[2], D_001F2488->values_14[3]);
        object->mode_45 = 1;
        state->speed_00 = -(1.0f / 25);
        object->timer_70 = 0.0f;
        for (i = 0; i < 8; i++)
            func_081010(links->blades_00[i]);
        links->cover_24->flags_64 |= 0x10;
        for (i = 0; i < MemberCount(links->debris_20); i++)
            Member(links->debris_20, i)->timer_70 = RandomRange(0.0f, 1.0f / 25);
    } else if (object->mode_45 == 1) {
        SpeedUp(state);
        object->timer_70 += 1.0f / 25;
        if (object->timer_70 >= 4.0f) {
            if (D_001F2484 != 0)
                func_07D450(object, D_001F2484, &state->voice_04, 0, 0, 0, 0, 1,
                            D_001F2484->values_14[0], D_001F2484->values_14[1], D_001F2484->values_14[2], D_001F2484->values_14[3]);
            object->released_46 = 0;
            object->mode_45 = 2;
        } else {
            unsigned int j;
            unsigned int count;

            func_17EB18(object);
            count = MemberCount(links->debris_20);
            for (j = 0; j < count; j++) {
                Object *piece = Member(links->debris_20, j);

                piece->timer_70 += (0.033333335f * STEP * STEP);
                piece->height_34 -= piece->timer_70;
                if (object->height_34 <= -23.0f)
                    func_079108(object, 1);
            }
        }
    } else if (object->mode_45 == 2) {
        char *point = func_019740();

        if (func_0810E8(links->trigger_28, point)) {
            if (D_0021C8C0.action_100 != 0x3B)
                D_0021C8C0.requested_102 = 0x3B;
            object->released_46 = 0;
        } else if (object->released_46 == 0) {
            D_0021C8C0.requested_102 = 0x3C;
            object->released_46 = 1;
        }
        SpeedUp(state);
        func_17EB18(object);
    }
}
