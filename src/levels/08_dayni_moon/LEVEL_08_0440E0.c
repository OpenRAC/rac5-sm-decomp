/* RAC5 role
 * Symbol: func_0440E0
 * Name: LeaveHeroState
 * Kind: inferred
 * Subsystem: Hero / State
 * Confidence: medium
 * Behavior: Applies the cleanup of the state that the hero leaves.
 * Evidence: Its case table has 70 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x0440E0; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x0440E0 */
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

extern int func_0703C8(char *player);
extern void func_070288(char *player, int flag);
extern void func_059E10(char *player);
extern void func_053AF0(char *player);
extern void func_06B970(PlayerTransition *player);
extern void func_05C038(char *player);
extern void func_084AC8(struct Effect *effect, float t, unsigned int index);
extern void func_052ED0(char *player);
extern void func_052E80(char *player);
extern void func_0411A8(int mode);
extern void func_08FE38(unsigned int value);
extern unsigned char g_bRenderPlayerShadow;

void func_0440E0(PlayerTransition *player)
{
    switch (player->state) {
    case 35:
        if (func_0703C8((char *)player))
            func_070288((char *)player, 0);
        break;
    case 31:
        func_059E10((char *)player);
        break;
    case 22:
        func_053AF0((char *)player);
        break;
    case 65:
    case 74:
        player->fieldDD4 = 0;
        break;
    case 37:
        func_06B970(player);
        break;
    case 63:
        player->field1B8 = 0;
        player->field120 = -0.012000001966953278f;
        break;
    case 55:
        func_05C038((char *)player);
        break;
    case 9:
    case 10:
    case 11:
        if (player->effect && player->effectMode == 1)
            func_084AC8(player->effect, 0.0f, 0);
        break;
    case 76:
        if (player->nextState == 20) {
            func_052ED0((char *)player);
            func_0411A8(1);
        }
finish_state:
        func_052E80((char *)player);
        goto end_transition;
    case 75:
        if (player->nextState == 20) {
            func_052E80((char *)player);
            func_052ED0((char *)player);
        }
        goto end_transition;
    case 78:
        if (player->nextState == 20)
            func_052ED0((char *)player);
        goto finish_state;
    case 77:
        if (player->nextState == 20) {
            func_052E80((char *)player);
            func_052ED0((char *)player);
            func_0411A8(1);
        }
end_transition:
        func_08FE38(2);
        break;
    case 27:
        g_bRenderPlayerShadow = 1;
        break;
    }
}
