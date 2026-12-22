/* RAC5 role
 * Symbol: func_132CB8
 * Name: StartVehicleStateAnimation
 * Kind: inferred
 * Subsystem: Vehicle minigame
 * Confidence: medium
 * Behavior: Starts the animation that belongs to a game state of the vehicle
 *   and hides the object in two of the states.
 * Evidence: Its case tables have 71 entries. The meaning of the single
 *   values is not confirmed.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x132CB8; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x132CB8 */
struct Animation {
    char pad00[8];
    float speed;
};

struct Vars {
    char pad00[2];
    unsigned char forward;
};

struct Moby {
    char pad00[0x48];
    struct Animation *animation;
    char pad4C[8];
    struct Vars *vars;
    char pad58[0xC];
    unsigned int flags64_0 : 5;
    unsigned int hidden : 1;
    unsigned int flags64_6 : 26;
};

extern int func_06F830(struct Moby *moby);
extern void func_06F640(struct Moby *moby, float start, unsigned int animation);
extern void func_06F718(struct Moby *moby, unsigned int animation, float blend, int c, int d, float start);

void func_132CB8(struct Moby *moby, int kind)
{
    struct Vars *vars = moby->vars;
    int animation;

    switch (kind) {
    case 44:
    case 50:
        animation = 0;
        break;
    case 48:
        animation = 7;
        break;
    case 42:
        animation = 3;
        break;
    case 46:
        animation = 1;
        break;
    case 45:
        animation = 2;
        break;
    case -1:
    case 61:
    default:
        animation = 5;
        break;
    }
    moby->hidden = kind == 61 || kind == 5;
    if (func_06F830(moby) != animation && animation >= 0) {
        switch (animation) {
        case 0:
            func_06F640(moby, 0.0f, 0);
            moby->animation->speed = 0.0f;
            break;
        case 1:
            func_06F718(moby, 1, 0.15f, 0, 1, 0.0f);
            moby->animation->speed = 1.0f;
            break;
        case 2:
            func_06F718(moby, 2, 0.15f, 0, 1, 0.0f);
            moby->animation->speed = 1.0f;
            break;
        case 3:
            func_06F718(moby, 3, 0.15f, 0, 1, 0.0f);
            moby->animation->speed = 1.0f;
            break;
        case 4:
            func_06F718(moby, 4, 0.15f, 0, 1, 0.0f);
            moby->animation->speed = 1.0f;
            break;
        case 5:
            if (vars->forward != 0) {
                func_06F718(moby, 5, 0.15f, 0, 1, 0.0f);
                moby->animation->speed = 1.0f;
            } else {
                func_06F718(moby, 5, 0.15f, 0, 1, 1.0f);
                moby->animation->speed = -1.0f;
            }
            break;
        case 6:
            func_06F718(moby, 6, 0.15f, 0, 1, 0.0f);
            moby->animation->speed = 1.0f;
            break;
        case 7:
            func_06F640(moby, 0.0f, 7);
            moby->animation->speed = 1.0f;
            break;
        }
    }
}
