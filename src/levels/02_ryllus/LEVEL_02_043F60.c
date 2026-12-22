/* RAC5 role
 * Symbol: func_043F60
 * Name: LeaveHeroState
 * Kind: inferred
 * Subsystem: Hero / State
 * Confidence: medium
 * Behavior: Applies the cleanup of the state that the hero leaves.
 * Evidence: Its case table has 70 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x043F60; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x043F60 */
struct Effect;
struct Action;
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
    struct Effect *effect;
    char pad5A8[0x3F8];
    int effectMode;
    char pad9A4[0x430];
    int fieldDD4;
} PlayerTransition;

extern int func_06FC18(char *player);
extern void func_06FAD8(char *player, int flag);
extern void func_059A20(char *player);
extern void func_053700(char *player);
extern void func_06B1C0(PlayerTransition *player);
extern void func_05BC48(char *player);
extern void func_083428(struct Effect *effect, float t, unsigned int index);
extern void func_052AE0(char *player);
extern void func_052A90(char *player);
extern void func_040FD8(int mode);
extern void func_08E718(unsigned int value);
extern unsigned char g_bRenderPlayerShadow;

void func_043F60(PlayerTransition *player)
{
    switch (player->state) {
    case 35:
        if (func_06FC18((char *)player))
            func_06FAD8((char *)player, 0);
        break;
    case 31:
        func_059A20((char *)player);
        break;
    case 22:
        func_053700((char *)player);
        break;
    case 65:
    case 74:
        player->fieldDD4 = 0;
        break;
    case 37:
        func_06B1C0(player);
        break;
    case 63:
        player->field1B8 = 0;
        player->field120 = -0.012000001966953278f;
        break;
    case 55:
        func_05BC48((char *)player);
        break;
    case 9:
    case 10:
    case 11:
        if (player->effect && player->effectMode == 1)
            func_083428(player->effect, 0.0f, 0);
        break;
    case 76:
        if (player->nextState == 20) {
            func_052AE0((char *)player);
            func_040FD8(1);
        }
finish_state:
        func_052A90((char *)player);
        goto end_transition;
    case 75:
        if (player->nextState == 20) {
            func_052A90((char *)player);
            func_052AE0((char *)player);
        }
        goto end_transition;
    case 78:
        if (player->nextState == 20)
            func_052AE0((char *)player);
        goto finish_state;
    case 77:
        if (player->nextState == 20) {
            func_052A90((char *)player);
            func_052AE0((char *)player);
            func_040FD8(1);
        }
end_transition:
        func_08E718(2);
        break;
    case 27:
        g_bRenderPlayerShadow = 1;
        break;
    }
}
