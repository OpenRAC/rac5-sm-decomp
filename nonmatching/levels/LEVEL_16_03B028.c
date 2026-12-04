/* LEVEL_16:0x03B028, 464 bytes. Handles cleanup when the player's state changes. */
/* The transition passes the player and the effect through two other views. */
typedef struct {
    char pad_00[0xDC];
    int wDC;
} PoseResetState;

typedef struct {
    char pad_00[0x24];
    unsigned int w24;
} PoseResetHeader;

typedef struct {
    char pad_00[0x40];
    PoseResetHeader *p40;
    char pad_44[4];
    PoseResetState *p48;
} PoseResetControl;

typedef struct {
    char pad_00[0x304];
    float f304, f308, f30C, f310;
    char pad_314[0x290];
    PoseResetControl *p5A4;
} PoseResetPlayer;

typedef struct {
    char pad0[0x40];
    char *hdr;
    unsigned char sel;
    char pad45[3];
    float *pose;
    char pad4C[0x64 - 0x4C];
    unsigned int flags;
} Effect;

struct Action {
    char pad00[0x78];
    unsigned int flags;
};
typedef struct {
    char pad00[0x100];
    short state;
    short nextState;
    char pad104[0x1C];
    float field120;
    char pad124[0x94];
    int field1B8;
    char pad1BC[0x3E0];
    struct Action *action;
    char pad5A0[4];
    Effect *effect;
    char pad5A8[0x3F8];
    int effectMode;
    char pad9A4[0x430];
    int fieldDD4;
} PlayerTransition;

extern int func_05D640(char *player);
extern void func_05D4F8(char *player, int flag);
extern void func_04D5A0(void *player);
extern void func_04A6E8(char *player);
extern void func_058B30(PoseResetPlayer *player);
extern void func_04F7B0(char *player);
extern void func_06FBD0(Effect *effect, float t, unsigned int index);
extern void func_049540(char *player);
extern void func_0494F0(char *player);
extern void func_038028(void *value);
extern void func_079328(unsigned int value);

void func_03B028(PlayerTransition *player)
{
    switch (player->state) {
    case 35:
        if (func_05D640((char *)player))
            func_05D4F8((char *)player, 0);
        break;
    case 31:
        func_04D5A0(player);
        break;
    case 22:
        func_04A6E8((char *)player);
        break;
    case 65:
    case 74:
        player->fieldDD4 = 0;
        break;
    case 37:
        func_058B30((PoseResetPlayer *)player);
        break;
    case 63:
        player->field1B8 = 0;
        player->field120 = -0.04800000786781311f;
        break;
    case 55:
        func_04F7B0((char *)player);
        break;
    case 9:
    case 10:
    case 11:
        if (player->effect && player->effectMode == 1)
            func_06FBD0(player->effect, 0.0f, 0);
        break;
    case 76:
        if (player->nextState == 20) {
            func_049540((char *)player);
            func_038028((void *)1);
        }
finish_state:
        func_0494F0((char *)player);
        goto end_transition;
    case 75:
        if (player->nextState == 20) {
            func_0494F0((char *)player);
            func_049540((char *)player);
        }
        goto end_transition;
    case 78:
        if (player->nextState == 20)
            func_049540((char *)player);
        goto finish_state;
    case 77:
        if (player->nextState == 20) {
            func_0494F0((char *)player);
            func_049540((char *)player);
            func_038028((void *)1);
        }
end_transition:
        func_079328(2);
        break;
    case 27:
        player->action->flags = (player->action->flags & 0xFFF0FFFFu) | 0x20000u;
        break;
    }
}

/* The pinned GNU EE object reproduces the 464-byte body and 280-byte
   table in levels 16 through 20 when linked with per-level calls.
   Accepted controls cover ten of the eleven varying call roles.
   With those controls alone, levels 17 through 20 first differ at +0x100.
   Reopen when the resolver can bind the 60-byte helper at LEVEL_16:0x049540
   and its other placements. */
