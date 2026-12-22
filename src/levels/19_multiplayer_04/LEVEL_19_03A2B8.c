/* RAC5 role
 * Symbol: func_03A2B8
 * Name: LeavePlayerState
 * Kind: inferred
 * Subsystem: Hero / State
 * Confidence: medium
 * Behavior: Applies the cleanup of the state that the player leaves.
 * Evidence: Its case table has 70 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x03A2B8; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x03A2B8 */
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

extern int func_05CAA0(char *player);
extern void func_05C958(char *player, int flag);
extern void func_04CA00(void *player);
extern void func_049B48(char *player);
extern void func_057F90(PoseResetPlayer *player);
extern void func_04EC10(char *player);
extern void func_06FC38(Effect *effect, float t, unsigned int index);
extern void func_0487D0(char *player);
extern void func_048780(char *player);
extern void func_037308(void *value);
extern void func_079810(unsigned int value);

void func_03A2B8(PlayerTransition *player)
{
    switch (player->state) {
    case 35:
        if (func_05CAA0((char *)player))
            func_05C958((char *)player, 0);
        break;
    case 31:
        func_04CA00(player);
        break;
    case 22:
        func_049B48((char *)player);
        break;
    case 65:
    case 74:
        player->fieldDD4 = 0;
        break;
    case 37:
        func_057F90((PoseResetPlayer *)player);
        break;
    case 63:
        player->field1B8 = 0;
        player->field120 = -0.04800000786781311f;
        break;
    case 55:
        func_04EC10((char *)player);
        break;
    case 9:
    case 10:
    case 11:
        if (player->effect && player->effectMode == 1)
            func_06FC38(player->effect, 0.0f, 0);
        break;
    case 76:
        if (player->nextState == 20) {
            func_0487D0((char *)player);
            func_037308((void *)1);
        }
finish_state:
        func_048780((char *)player);
        goto end_transition;
    case 75:
        if (player->nextState == 20) {
            func_048780((char *)player);
            func_0487D0((char *)player);
        }
        goto end_transition;
    case 78:
        if (player->nextState == 20)
            func_0487D0((char *)player);
        goto finish_state;
    case 77:
        if (player->nextState == 20) {
            func_048780((char *)player);
            func_0487D0((char *)player);
            func_037308((void *)1);
        }
end_transition:
        func_079810(2);
        break;
    case 27:
        player->action->flags = (player->action->flags & 0xFFF0FFFFu) | 0x20000u;
        break;
    }
}
