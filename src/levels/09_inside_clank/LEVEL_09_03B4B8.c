/* RAC5 role
 * Symbol: func_03B4B8
 * Name: LeaveHeroState
 * Kind: inferred
 * Subsystem: Hero / State
 * Confidence: medium
 * Behavior: Applies the cleanup of the state that the hero leaves.
 * Evidence: Its case table has 70 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x03B4B8; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x03B4B8 */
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

extern int func_067780(char *player);
extern void func_067640(char *player, int flag);
extern void func_0511E8(char *player);
extern void func_04AEC8(char *player);
extern void func_062D28(PlayerTransition *player);
extern void func_053410(char *player);
extern void func_0795D8(struct Effect *effect, float t, unsigned int index);
extern void func_04A2A8(char *player);
extern void func_04A258(char *player);
extern void func_038580(int mode);
extern void func_0847A0(unsigned int value);
extern unsigned char g_bRenderPlayerShadow;

void func_03B4B8(PlayerTransition *player)
{
    switch (player->state) {
    case 35:
        if (func_067780((char *)player))
            func_067640((char *)player, 0);
        break;
    case 31:
        func_0511E8((char *)player);
        break;
    case 22:
        func_04AEC8((char *)player);
        break;
    case 65:
    case 74:
        player->fieldDD4 = 0;
        break;
    case 37:
        func_062D28(player);
        break;
    case 63:
        player->field1B8 = 0;
        player->field120 = -0.012000001966953278f;
        break;
    case 55:
        func_053410((char *)player);
        break;
    case 9:
    case 10:
    case 11:
        if (player->effect && player->effectMode == 1)
            func_0795D8(player->effect, 0.0f, 0);
        break;
    case 76:
        if (player->nextState == 20) {
            func_04A2A8((char *)player);
            func_038580(1);
        }
finish_state:
        func_04A258((char *)player);
        goto end_transition;
    case 75:
        if (player->nextState == 20) {
            func_04A258((char *)player);
            func_04A2A8((char *)player);
        }
        goto end_transition;
    case 78:
        if (player->nextState == 20)
            func_04A2A8((char *)player);
        goto finish_state;
    case 77:
        if (player->nextState == 20) {
            func_04A258((char *)player);
            func_04A2A8((char *)player);
            func_038580(1);
        }
end_transition:
        func_0847A0(2);
        break;
    case 27:
        g_bRenderPlayerShadow = 1;
        break;
    }
}
