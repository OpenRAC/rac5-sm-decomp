/* RAC5 role
 * Symbol: func_17FE80
 * Name: UpdateWrenchEffect
 * Kind: descriptive
 * Subsystem: Weapons
 * Confidence: high
 * Behavior: Starts a colored wrench effect, tracks its position and cleans it up when
 *   finished. Variant 2 checks the path every third frame and queues hits.
 * Evidence: UpdateWrench calls this state handler. State 3 clears the owner's effect
 *   flag, sets the timer to 25 and resets the effect.
 * Scope: SCES_550.19, LEVEL_16.REL + 0x1811F8
 */
#define EFFECT_LAST_POSITION D_001EB4F8
#define EFFECT_FRAME_COUNTER D_001A1AE4
#define EFFECT_TEMPLATE D_001D93C0
#define READ_EFFECT_WEIGHT func_06FB28
#define PREPARE_EFFECT func_10CC80
#define SET_EFFECT_COLOR func_180248
#define STEP_EFFECT func_10D038
#define UPDATE_EFFECT_BLEND func_06FCA8
#define RECORD_EFFECT_POSITION func_18C828
#define QUERY_EFFECT_PATH func_01EBF0
#define QUEUE_EFFECT_PROBE func_18C8C0
#define SET_OWNER_EFFECT_ENABLED func_05D970
#define FINISH_EFFECT func_1802F8
#define RESET_EFFECT func_10CE98
#include "mp_effect_handler_layout.h" /* sha256: 5eec529e72d0be9d944d7ffca3cede6f1318aed62dd251e8a45bd90d956cea92 */

void func_17FE80(Obj *o)
{
    St *st;
    Owner *own;
    unsigned int color;
    int w;
    Probe pr;
    float a[4];
    float b[4];
    float c[4];
    float len[4];

    st = o->st;
    own = st->own;
    switch (o->state) {
    case 0:
    case 1:
        if (!(READ_EFFECT_WEIGHT(own->h59C) >= 1.1f) && own->w36C == 0x37)
            return;
        own->flags |= 0x80000000000ULL;
        PREPARE_EFFECT(st->sub, o, own->h59C, (char *)st->own + 0x60);
        w = own->w5D0;
        if (w != 1 && w != 0xD) {
            color = 0xAA22AADD;
            if (w == 6 || w == 0xC || w == 4)
                color = 0xFFFFFF89;
            else if (w == 5)
                color = 0xFF002080;
            else if (w == 3 || w == 9)
                color = 0xFFC47AAB;
            else if (w == 2 || w == 10)
                color = 0xFF558C70;
            SET_EFFECT_COLOR(o, (int)color);
            STEP_EFFECT(st->sub, o, own->h59C, EFFECT_TEMPLATE);
        }
        o->state = 2;
        break;
    case 2:
        EFFECT_LAST_POSITION = o->pos;
        if (STEP_EFFECT(st->sub, o, own->h59C, EFFECT_TEMPLATE) != 0) {
            o->state = 3;
            if (st->f84 < 1.0f) {
                if (own->w36C == 0x37)
                    UPDATE_EFFECT_BLEND(own->h59C, 0x37, 0.2f, 0, 1, 2.6666667f);
            }
        }
        if (own->w5D0 == 2 && EFFECT_FRAME_COUNTER % 3 == 0) {
            RECORD_EFFECT_POSITION(&o->pos.x, 1);
            pr.hit = 0;
            len[0] = 50.0f;
            MulAdd(a, &o->pos.x, &own->vel.x, 0.3f);
            Neg(b, &own->vel.x);
            QUERY_EFFECT_PATH(10.0f, len, &pr, a, b, 0x28, 0, 0);
            if (pr.hit != 0) {
                MulAdd(c, a, b, len[0]);
                QUEUE_EFFECT_PROBE((int)c, (int)&pr, 0);
            }
        }
        break;
    case 3:
        if (own->s100 != 0x24)
            o->state = 0;
        own->flags &= ~0x80000000000ULL;
        st->fDC = 25.0f;
        SET_OWNER_EFFECT_ENABLED((char *)st->own, 0);
        FINISH_EFFECT((char *)o);
        RESET_EFFECT(st->sub);
        break;
    }
}
