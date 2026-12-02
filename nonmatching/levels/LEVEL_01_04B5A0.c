/* USA LEVEL_01.REL:0x04B5A0, 1,620-byte body.
 * Advances animation timers and requests transitions through the current
 * animation set. The repeated queries are intentional.
 * Pinned GNU EE -O2 -G0 links 1,588 bytes with 267 differing words in
 * LEVEL_01. First difference at +0x18C is the pending-animation branch.
 * Reopen with evidence for the separate fall-through and phase reset forms.
 */
typedef struct {
    unsigned char pad_00[0x45];
    unsigned char phase;
} Animation;

typedef struct {
    unsigned char pad_000[0x100];
    short mode;
    short requested_mode;
    unsigned char pad_104[0x268];
    int queued_animation;
    unsigned char pad_370[0xC];
    int current_animation;
    unsigned char pad_380[8];
    int animation_group;
    unsigned char pad_38c[4];
    unsigned char pending_animation;
    unsigned char pad_391[0x12F];
    float angle_4c0;
    unsigned char pad_4c4[4];
    int state_4c8;
    unsigned char pad_4cc[0xC];
    float angle_4d8;
    unsigned char pad_4dc[4];
    int state_4e0;
    unsigned char pad_4e4[0x10];
    float angle_4f4;
    unsigned char pad_4f8[0xAC];
    Animation *animation;
    unsigned char pad_5a8[0x3F8];
    int animation_set;
    unsigned char pad_9a4[0x29];
    unsigned char transitions_enabled;
    unsigned char pad_9ce[0xE];
    float timer_9dc;
    float timer_9e0;
} Player;

extern float D_00231930;
extern int func_023B38(Player *player);
extern unsigned char func_023B70(Player *player);
extern void func_06AFD8(Player *player, int animation, int secondary, int group);

static inline void ClearAnimationPhase(Player *player)
{
    Animation *animation = player->animation;

    if (animation && animation->phase >= 4 && animation->phase < 0xFE)
        animation->phase = 0;
}

void func_04B5A0(Player *player)
{
    if (player->animation) {
        if (func_023B38(player) == 3) {
            player->timer_9e0 = 10.000199317932129f;
            if (player->timer_9dc != 0.0f) {
                player->timer_9dc -= D_00231930;
                if (player->timer_9dc < 0.0f)
                    player->timer_9dc = 0.0f;
                func_06AFD8(player, 0xFFFF, 0xFFFF, 0x34);
            } else {
                goto request_4c;
            }
        } else if (func_023B38(player) == 5) {
            if (player->animation_group == 0x34 ||
                (player->current_animation != 0x5B && player->current_animation != 0x59) ||
                !player->pending_animation)
                func_06AFD8(player, 0x5B, 0xFFFF, 2);
        } else if (func_023B38(player) == 6) {
            player->timer_9e0 = 10.000199317932129f;
            if (player->timer_9dc != 0.0f) {
                player->timer_9dc -= 1.0f;
                if (player->timer_9dc < 0.0f)
                    player->timer_9dc = 0.0f;
                func_06AFD8(player, 0xFFFF, 0xFFFF, 0x34);
            } else {
request_4c:
                if (player->animation_group == 0x34 || player->current_animation != 0x4C ||
                    !player->pending_animation)
                    func_06AFD8(player, 0x4C, 0xFFFF, 2);
            }
        } else if (player->animation_group == 2 || !player->pending_animation) {
            player->timer_9dc = 10.000199317932129f;
            if (player->timer_9e0 != 0.0f) {
                player->timer_9e0 -= D_00231930;
                if (player->timer_9e0 < 0.0f)
                    player->timer_9e0 = 0.0f;
                func_06AFD8(player, 0xFFFF, 0xFFFF, 0x34);
            } else {
                func_06AFD8(player, 0, 0xFFFF, 0x34);
            }
        }
    } else {
        player->timer_9dc = 10.000199317932129f;
        player->timer_9e0 = 10.000199317932129f;
    }

    if (player->animation && player->transitions_enabled && player->animation_set != 1 &&
        (func_023B38(player) == 2 || func_023B38(player) == 3) && player->mode == 1) {
        if (func_023B38(player) == 3)
            func_06AFD8(player, 0x4C, 0xFFFF, 2);
        else
            func_06AFD8(player, 0x5B, 0xFFFF, 0x34);

        if (func_023B38(player) == 3)
            player->angle_4f4 = -0.0872664675f;
        else if (player->animation_set == 0xD)
            player->angle_4f4 = 0.7853981853f;
        else
            player->angle_4f4 = 0.5235987902f;
    } else {
        player->angle_4f4 = 0.0f;
    }

    if (!player->animation || !player->transitions_enabled || player->animation_set == 1)
        return;

    if (func_023B38(player) == 2 && func_023B70(player) == 4 &&
        player->requested_mode != 0x17 && player->mode != 0x17 &&
        player->queued_animation != 0x19) {
        if (player->queued_animation != 0x1A) {
            player->state_4c8 = 0;
            player->angle_4c0 = 0.8726646304f;
        }
        ClearAnimationPhase(player);
    }

    if (func_023B38(player) == 3 &&
        (func_023B70(player) == 8 || func_023B70(player) == 9) &&
        player->requested_mode != 0x38 && player->mode != 0x38 &&
        player->queued_animation != 0x48)
        ClearAnimationPhase(player);

    if (func_023B38(player) == 4 && func_023B70(player) == 5 &&
        player->requested_mode != 0x1E && player->mode != 0x1E &&
        player->queued_animation != 0x27) {
        func_06AFD8(player, 0x28, 0, 0x34);
        ClearAnimationPhase(player);
    }

    if (func_023B38(player) == 5 &&
        (func_023B70(player) == 6 || func_023B70(player) == 4) &&
        player->requested_mode != 0x45 && player->mode != 0x45 &&
        player->queued_animation != 0x59) {
        if (player->queued_animation != 0x5A) {
            if (func_023B70(player) == 6) {
                player->state_4e0 = 0;
                player->angle_4d8 = -0.8726646304f;
            } else {
                player->state_4c8 = 0;
                player->angle_4c0 = 0.8726646304f;
            }
        }
        ClearAnimationPhase(player);
    }

    if (func_023B38(player) == 8) {
        if (func_023B70(player) == 0xA) {
            if (player->queued_animation != 0x4E && player->requested_mode != 0x3D &&
                player->mode != 0x3D && player->current_animation != 0x4E)
                func_06AFD8(player, 0x4E, 0xFFFF, 0x34);
        } else if (player->current_animation == 0x4E) {
            func_06AFD8(player, 0xFFFF, 0xFFFF, 0x34);
        }
    }
}
