/*
 * USA LEVEL_01.REL, [0x1B90D8, 0x1B9240). The pinned GCC and GNU assembler
 * reproduce all 360 bytes at Pokitaru. With accepted local call and data
 * controls, the other ten sites first differ at +0x88 (+0x94 in LEVEL_10).
 * Reopen when the resolver can independently bind the track-name string
 * at the paired offsets +0x88 and +0x94 in each module.
 */

typedef struct {
    unsigned char pad_00[0x14];
    union {
        unsigned short combined;
        struct {
            unsigned char low;
            unsigned char high;
        } byte;
    } choice;
    unsigned char pad_16[6];
    unsigned char menu_value;
} LevelState;

typedef struct {
    unsigned char pad_00[0x90];
    unsigned int selection;
    int link_value;
} ObjectState;

typedef struct {
    unsigned char pad_00[0x30];
    float position[3];
    unsigned char pad_3c[9];
    unsigned char mode;
    unsigned char pad_46[0xe];
    LevelState *level_state;
    ObjectState *object_state;
} Object;

typedef struct {
    unsigned char pad_00[0xdc];
    int link_value;
} PlayerPartState;

typedef struct {
    unsigned char pad_00[0x48];
    PlayerPartState *state;
} PlayerPart;

typedef struct {
    unsigned char pad_00[0x100];
    short kind;
    unsigned char pad_102[0x49a];
    PlayerPart *part;
} Player;

extern Player D_00235140;
extern int D_0021A7F0;
extern const char D_00228610[];
extern void *D_00208E70;
extern unsigned int D_001F3FB8;
extern int func_038A38(char *);
extern void func_001138(int);
extern void func_028448(unsigned int, int);
extern int func_0283E8(void);
extern void MEMCARD_SetDanSkinUnlocked__FUi(unsigned int);
extern void func_0B8F68(const char *track, int message_id);
extern void func_07C670(void *, int);
extern int func_1332A0(int);
extern void func_023D48(Player *, int);
extern void func_07D550(float);
extern int SND_PlayPositionalSound(void *, const float *, float, void **, unsigned int)
    __asm__("SND_PlayPositionalSound__FP9GDE_SoundPC4VEC3fPP14SND_PositionalUi");

void func_1B90D8(Object *object)
{
    LevelState *state = object->level_state;
    ObjectState *params = object->object_state;
    Player *player = &D_00235140;

    if ((unsigned char)func_038A38((char *)player) == 0
        && state->choice.combined == 0)
        func_001138(0);
    func_028448(params->selection, state->menu_value);
    if (func_0283E8()) {
        object->mode = 2;
        MEMCARD_SetDanSkinUnlocked__FUi(1);
    } else {
        func_0B8F68(D_00228610, 0x292);
        func_07C670(object, 1);
    }
    func_1332A0(D_0021A7F0);
    if (!func_038A38((char *)player) && state->choice.byte.high == 0) {
        player->kind = state->choice.byte.low != 0 ? 31 : 0;
        func_023D48(player, 1);
        func_07D550(1.0f);
        player->part->state->link_value = params->link_value;
    }
    if (state->choice.byte.high != 0 && D_0021A7F0 == 3 && D_00208E70 != 0)
        SND_PlayPositionalSound(D_00208E70, object->position, 0.0f, 0, D_001F3FB8);
}
