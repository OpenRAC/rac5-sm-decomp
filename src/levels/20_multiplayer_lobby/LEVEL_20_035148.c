/* RAC5 role
 * Symbol: func_035148
 * Name: LeavePlayerState
 * Kind: inferred
 * Subsystem: Hero / State
 * Confidence: medium
 * Behavior: Applies the cleanup of the state that the player leaves.
 * Evidence: Its case table has 70 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x035148; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x035148 */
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

extern int func_056C68(char *player);
extern void func_056B20(char *player, int flag);
extern void func_046BC8(void *player);
extern void func_043D10(char *player);
extern void func_052158(PoseResetPlayer *player);
extern void func_048DD8(char *player);
extern void func_05EBD8(Effect *effect, float t, unsigned int index);
extern void func_042B68(char *player);
extern void func_042B18(char *player);
extern void func_032310(void *value);
extern void func_066F98(unsigned int value);

void func_035148(PlayerTransition *player)
{
    switch (player->state) {
    case 35:
        if (func_056C68((char *)player))
            func_056B20((char *)player, 0);
        break;
    case 31:
        func_046BC8(player);
        break;
    case 22:
        func_043D10((char *)player);
        break;
    case 65:
    case 74:
        player->fieldDD4 = 0;
        break;
    case 37:
        func_052158((PoseResetPlayer *)player);
        break;
    case 63:
        player->field1B8 = 0;
        player->field120 = -0.04800000786781311f;
        break;
    case 55:
        func_048DD8((char *)player);
        break;
    case 9:
    case 10:
    case 11:
        if (player->effect && player->effectMode == 1)
            func_05EBD8(player->effect, 0.0f, 0);
        break;
    case 76:
        if (player->nextState == 20) {
            func_042B68((char *)player);
            func_032310((void *)1);
        }
finish_state:
        func_042B18((char *)player);
        goto end_transition;
    case 75:
        if (player->nextState == 20) {
            func_042B18((char *)player);
            func_042B68((char *)player);
        }
        goto end_transition;
    case 78:
        if (player->nextState == 20)
            func_042B68((char *)player);
        goto finish_state;
    case 77:
        if (player->nextState == 20) {
            func_042B18((char *)player);
            func_042B68((char *)player);
            func_032310((void *)1);
        }
end_transition:
        func_066F98(2);
        break;
    case 27:
        player->action->flags = (player->action->flags & 0xFFF0FFFFu) | 0x20000u;
        break;
    }
}
