/* RAC5 role
 * Symbol: func_19B0E8
 * Name: CycleTurretTriggerTint
 * Kind: descriptive
 * Subsystem: Actors / Turrets
 * Confidence: high
 * Behavior: Waits, blends from white to 0x22000055, holds that tint and blends back. Both
 *   waits advance by 1/25 second.
 * Evidence: UpdateTurretTrigger uses this cycle. States one and three reverse the color
 *   arguments to the blend routine. The return to idle clears flag 0x40.
 * Scope: SCES_550.19, LEVEL_06.REL + 0x19C5E8
 */
typedef struct {
    char pad_00[0x30];
    float t_30;
    char pad_34[9];
    unsigned char cnt_3D;
} Prog;

typedef struct {
    char pad_00[0x46];
    unsigned char state_46;
    char pad_47[0xD];
    Prog *p_54;
    char pad_58[0xC];
    int flags_64;
    unsigned int color_68;
} Obj;

extern unsigned int func_117620(unsigned int c0, unsigned int c1, float t);

void func_19B0E8(Obj *o, float a, float rate, float b)
{
    Prog *p;

    p = o->p_54;
    if (o->state_46 == 0) {
        float t;

        t = p->t_30 + (1.0f / 25.0f);
        p->t_30 = t;
        if (a < t) {
            p->cnt_3D++;
            o->state_46 = 1;
            p->t_30 = 0.0f;
            o->color_68 = 0xFFFFFFFF;
            o->flags_64 |= 0x40;
        }
    } else if (o->state_46 == 1) {
        float t;

        t = p->t_30 + rate;
        p->t_30 = t;
        if (t <= 1.0f) {
            o->color_68 = func_117620(0xFFFFFFFF, 0x22000055, t);
        } else {
            o->state_46 = 2;
            o->color_68 = 0x22000055;
            p->t_30 = 0.0f;
        }
    } else if (o->state_46 == 3) {
        float t;

        t = p->t_30 + rate;
        p->t_30 = t;
        if (t <= 1.0f) {
            o->color_68 = func_117620(0x22000055, 0xFFFFFFFF, t);
        } else {
            o->state_46 = 0;
            p->t_30 = 0.0f;
            o->flags_64 &= ~0x40;
        }
    } else if (o->state_46 == 2) {
        float t;

        t = p->t_30 + (1.0f / 25.0f);
        p->t_30 = t;
        if (b < t) {
            o->state_46 = 3;
            p->t_30 = 0.0f;
            o->color_68 = 0x22000055;
            o->flags_64 |= 0x40;
        }
    }
}
