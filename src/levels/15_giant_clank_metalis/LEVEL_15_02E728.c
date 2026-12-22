/* RAC5 role
 * Symbol: func_02E728
 * Name: SetHeroPartVisible
 * Kind: inferred
 * Subsystem: Hero / Display
 * Confidence: medium
 * Behavior: Shows or hides one part of the hero (gadgets, helmet, body) and
 *   copies the display flags to the attached object.
 * Evidence: Its case table has 6 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_15.REL + 0x02E728, LEVEL_21.REL + 0x02E728; 20
 *   complete USA placements share this behavior
 */

/* LEVEL_15.REL:0x02E728 */
struct Part {
    char pad00[0x74];
    unsigned short flags;
};

struct Hero {
    char pad000[0x10C];
    unsigned short flags;
    char pad10E[0x48E];
    struct Part *body;
    char pad5A0[0x18];
    struct Part *held;
    char pad5BC[0xC];
    struct Part *other;
    char pad5CC[0x394];
    unsigned long status;
};

extern int func_02E8B0(struct Hero *hero);

void func_02E728(struct Hero *hero, int part, int visible)
{
    switch (part) {
    case 2:
    case 3:
        if (visible) {
            hero->flags &= ~0x40;
        } else {
            hero->flags |= 0x40;
        }
        if (visible) {
            hero->flags &= ~2;
        } else {
            hero->flags |= 2;
        }
        break;
    case 4:
    case 5:
        if (visible) {
            hero->flags &= ~4;
        } else {
            hero->flags |= 4;
        }
        if (func_02E8B0(hero) == 0) {
            if (hero->held != 0) {
                if (visible) {
                    hero->held->flags &= ~2;
                } else {
                    hero->held->flags |= 2;
                }
            } else {
                if (visible) {
                    hero->flags &= ~0x20;
                } else {
                    hero->flags |= 0x20;
                }
            }
        }
        break;
    case 0:
        if (visible) {
            hero->flags &= ~8;
        } else {
            hero->flags |= 8;
        }
        if (hero->other == 0 || func_02E8B0(hero) != 0) {
            if (visible) {
                hero->flags &= ~0x20;
            } else {
                hero->flags |= 0x20;
            }
        } else if (hero->held != 0) {
            hero->held->flags |= 2;
        }
        break;
    case 1:
        if (visible) {
            hero->flags &= ~0x10;
        } else {
            hero->flags |= 0x10;
        }
        break;
    }
    if ((hero->status & 0x4000000000000) == 0) {
        hero->body->flags = hero->flags;
    }
}
