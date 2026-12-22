/* RAC5 role
 * Symbol: func_03F5A8
 * Name: LeaveHeroState
 * Kind: inferred
 * Subsystem: Hero / State
 * Confidence: medium
 * Behavior: Applies the cleanup of the state that the hero leaves.
 * Evidence: Its case table has 70 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x03F5A8; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x03F5A8 */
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

extern int func_06B888(char *player);
extern void func_06B748(char *player, int flag);
extern void func_0552D8(char *player);
extern void func_04EFB8(char *player);
extern void func_066E30(PlayerTransition *player);
extern void func_057500(char *player);
extern void func_07ECC0(struct Effect *effect, float t, unsigned int index);
extern void func_04E398(char *player);
extern void func_04E348(char *player);
extern void func_03C670(int mode);
extern void func_089EB8(unsigned int value);
extern unsigned char g_bRenderPlayerShadow;

void func_03F5A8(PlayerTransition *player)
{
    switch (player->state) {
    case 35:
        if (func_06B888((char *)player))
            func_06B748((char *)player, 0);
        break;
    case 31:
        func_0552D8((char *)player);
        break;
    case 22:
        func_04EFB8((char *)player);
        break;
    case 65:
    case 74:
        player->fieldDD4 = 0;
        break;
    case 37:
        func_066E30(player);
        break;
    case 63:
        player->field1B8 = 0;
        player->field120 = -0.012000001966953278f;
        break;
    case 55:
        func_057500((char *)player);
        break;
    case 9:
    case 10:
    case 11:
        if (player->effect && player->effectMode == 1)
            func_07ECC0(player->effect, 0.0f, 0);
        break;
    case 76:
        if (player->nextState == 20) {
            func_04E398((char *)player);
            func_03C670(1);
        }
finish_state:
        func_04E348((char *)player);
        goto end_transition;
    case 75:
        if (player->nextState == 20) {
            func_04E348((char *)player);
            func_04E398((char *)player);
        }
        goto end_transition;
    case 78:
        if (player->nextState == 20)
            func_04E398((char *)player);
        goto finish_state;
    case 77:
        if (player->nextState == 20) {
            func_04E348((char *)player);
            func_04E398((char *)player);
            func_03C670(1);
        }
end_transition:
        func_089EB8(2);
        break;
    case 27:
        g_bRenderPlayerShadow = 1;
        break;
    }
}
