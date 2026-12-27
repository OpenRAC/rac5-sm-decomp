/* RAC5 role
 * Symbol: func_043AA0
 * Name: SetPlayerTurnRate
 * Kind: descriptive
 * Subsystem: Player / Movement
 * Confidence: high
 * Behavior: Normalizes horizontal movement when moving and selects a turn rate by speed,
 *   state and flags. State 15 uses 0.072 and moving state 73 can use 0.144.
 * Evidence: UpdatePlayerState calls this routine. Most gear rates use a factor of 1.2
 *   before StepAngleSpring applies the turn.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x043B98
 */
#define HERO_MOVE_GEAR D_001A2170
#define APPLY_HERO_MOVE func_044178
#include "hero_mp_move_rate_layout.h" /* sha256: 869cd049e4cd2ac7e48b306ee56739089cba245bc0b0cd5893b5509538c022bc */

void func_043AA0(Hero *h)
{
    Move *m;
    Vec4 v;
    float speed;
    int k;

    m = &h->move_C0;
    if (m != 0) {
        speed = m->speed;
        v = m->v;
        if (speed != 0.0f) {
            v.y = 0.0f;
            Normalize(h->dir_210, &v);
        }
        h->speed_26C = speed;
        if (h->state_100 == 15) {
            h->rate_240 = 0.072f;
        } else if (h->state_100 == 59) {
            if (speed == 0.0f) {
                k = 0;
            } else {
                k = 2;
            }
            h->rate_240 = HERO_MOVE_GEAR[k].spd_00 * 1.2000000476837158f * 0.5f;
        } else if (speed == 0.0f) {
            h->rate_240 = 0.0f;
        } else if (h->flags_960 & 0x10000000000LL) {
            h->rate_240 = HERO_MOVE_GEAR[4].f_04 * 1.2000000476837158f;
        } else if (h->state_100 == 52) {
            h->rate_240 = HERO_MOVE_GEAR[6].f_04 * 2.75f;
        } else if (h->state_100 == 73) {
            h->rate_240 = 0.144f;
        } else {
            k = (speed < HERO_MOVE_GEAR[1].f_14) ? 1 : 2;
            h->rate_240 = HERO_MOVE_GEAR[k].spd_00 * 1.2000000476837158f;
        }
    }
    APPLY_HERO_MOVE(h);
}
