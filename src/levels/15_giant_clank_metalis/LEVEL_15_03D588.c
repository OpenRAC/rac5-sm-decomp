/* RAC5 role
 * Symbol: func_03D588
 * Name: UpdateGadgetArmAnimation
 * Kind: descriptive
 * Subsystem: Player / Animation
 * Confidence: medium
 * Behavior: Per-frame update of the arm animation while a gadget object is
 *   held. Depending on the action group it counts one of two timers down and
 *   requests an animation on the arm layer, sets the arm angle for the idle
 *   state, and restarts the move of the gadget while the matching body action
 *   runs.
 * Evidence: func_01DFC0 and func_01DFF8 classify the current action and
 *   func_05C000 receives the requested animation numbers; the timers step by
 *   the frame time D_00179AB0. The animation and state numbers are not named
 *   in the data.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x03D588, LEVEL_21.REL + 0x03D588; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x03D588 */
typedef struct {
    char pad00[0x45];
    unsigned char move;
} Gadget;

typedef struct {
    char pad000[0x100];
    short state;
    short next_state;
    char pad104[0x36C - 0x104];
    int body_animation;
    char pad370[0x37C - 0x370];
    int arm_animation;
    char pad380[0x388 - 0x380];
    int arm_layer;
    char pad38C[0x390 - 0x38C];
    unsigned char arm_busy;
    char pad391[0x4C0 - 0x391];
    float left_angle;
    char pad4C4[4];
    int left_phase;
    char pad4CC[0x4D8 - 0x4CC];
    float right_angle;
    char pad4DC[4];
    int right_phase;
    char pad4E4[0x4F4 - 0x4E4];
    float arm_angle;
    char pad4F8[0x5A4 - 0x4F8];
    Gadget *gadget;
    char pad5A8[0x9A0 - 0x5A8];
    int gadget_id;
    char pad9A4[0x9CD - 0x9A4];
    unsigned char gadget_ready;
    char pad9CE[0x9DC - 0x9CE];
    float raise_timer;
    float lower_timer;
} Player;

typedef struct {
    unsigned char on;
} Flag;

extern float D_00179AB0;

extern int func_01DFC0(Player *player);
extern unsigned char func_01DFF8(Player *player);
extern void func_05C000(Player *player, int animation, int next, int layer);

static __inline__ Flag IsGadgetReady(Player *player)
{
    Flag ready;

    ready.on = 0;
    if (player->gadget_ready)
        ready.on = player->gadget_id != 1;
    return ready;
}

static __inline__ void ResetMove(Player *player)
{
    Gadget *gadget = player->gadget;

    if (gadget != 0 && gadget->move >= 4 && gadget->move < 0xFE)
        gadget->move = 0;
}

void func_03D588(Player *player)
{
    if (player->gadget != 0) {
        if (func_01DFC0(player) == 3) {
            player->lower_timer = 10.000199317932129f;
            if (player->raise_timer != 0.0f) {
                player->raise_timer -= D_00179AB0;
                if (player->raise_timer < 0.0f)
                    player->raise_timer = 0.0f;
                func_05C000(player, 0xFFFF, 0xFFFF, 0x34);
            } else {
                if (player->arm_layer == 0x34 || player->arm_animation != 0x4C || !player->arm_busy)
                    func_05C000(player, 0x4C, 0xFFFF, 2);
            }
        } else if (func_01DFC0(player) == 5) {
            if (player->arm_layer == 0x34 || (player->arm_animation != 0x5B && player->arm_animation != 0x59) || !player->arm_busy)
                func_05C000(player, 0x5B, 0xFFFF, 2);
        } else if (func_01DFC0(player) == 6) {
            player->lower_timer = 10.000199317932129f;
            if (player->raise_timer != 0.0f) {
                player->raise_timer -= 1.0f;
                if (player->raise_timer < 0.0f)
                    player->raise_timer = 0.0f;
                func_05C000(player, 0xFFFF, 0xFFFF, 0x34);
            } else {
                if (player->arm_layer == 0x34 || player->arm_animation != 0x4C || !player->arm_busy)
                    func_05C000(player, 0x4C, 0xFFFF, 2);
            }
        } else if (player->arm_layer == 2 || !player->arm_busy) {
            player->raise_timer = 10.000199317932129f;
            if (player->lower_timer != 0.0f) {
                player->lower_timer -= D_00179AB0;
                if (player->lower_timer < 0.0f)
                    player->lower_timer = 0.0f;
                func_05C000(player, 0xFFFF, 0xFFFF, 0x34);
            } else {
                func_05C000(player, 0, 0xFFFF, 0x34);
            }
        } else {
            player->lower_timer = 10.000199317932129f;
            player->raise_timer = 10.000199317932129f;
        }
    } else {
        player->lower_timer = 10.000199317932129f;
        player->raise_timer = 10.000199317932129f;
    }

    if (player->gadget != 0 && IsGadgetReady(player).on && (func_01DFC0(player) == 2 || func_01DFC0(player) == 3) && player->state == 1) {
        if (func_01DFC0(player) == 3)
            func_05C000(player, 0x4C, 0xFFFF, 2);
        else
            func_05C000(player, 0x5B, 0xFFFF, 0x34);
        if (func_01DFC0(player) == 3)
            player->arm_angle = -0.0872664675116539f;
        else if (player->gadget_id == 0xD)
            player->arm_angle = 0.7853981852531433f;
        else
            player->arm_angle = 0.5235987901687622f;
    } else {
        player->arm_angle = 0.0f;
    }

    if (player->gadget != 0 && IsGadgetReady(player).on) {
        if (func_01DFC0(player) == 2 && func_01DFF8(player) == 4 && player->next_state != 0x17 && player->state != 0x17
            && player->body_animation != 0x19) {
            if (player->body_animation != 0x1A) {
                player->left_angle = 0.8726646304130554f;
                player->left_phase = 0;
            }
            ResetMove(player);
        }
        if (func_01DFC0(player) == 3 && (func_01DFF8(player) == 8 || func_01DFF8(player) == 9) && player->next_state != 0x38
            && player->state != 0x38 && player->body_animation != 0x48)
            ResetMove(player);
        if (func_01DFC0(player) == 4 && func_01DFF8(player) == 5 && player->next_state != 0x1E && player->state != 0x1E
            && player->body_animation != 0x27) {
            func_05C000(player, 0x28, 0, 0x34);
            ResetMove(player);
        }
        if (func_01DFC0(player) == 5 && (func_01DFF8(player) == 6 || func_01DFF8(player) == 4) && player->next_state != 0x45
            && player->state != 0x45 && player->body_animation != 0x59) {
            if (player->body_animation != 0x5A) {
                if (func_01DFF8(player) == 6) {
                    player->right_angle = -0.8726646304130554f;
                    player->right_phase = 0;
                } else {
                    player->left_angle = 0.8726646304130554f;
                    player->left_phase = 0;
                }
            }
            ResetMove(player);
        }
        if (func_01DFC0(player) == 8) {
            if (func_01DFF8(player) == 0xA) {
                if (player->body_animation != 0x4E && player->next_state != 0x3D && player->state != 0x3D && player->arm_animation != 0x4E)
                    func_05C000(player, 0x4E, 0xFFFF, 0x34);
            } else if (player->arm_animation == 0x4E) {
                func_05C000(player, 0xFFFF, 0xFFFF, 0x34);
            }
        }
    }
}
