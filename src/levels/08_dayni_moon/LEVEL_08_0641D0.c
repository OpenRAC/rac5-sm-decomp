/* RAC5 role
 * Symbol: func_0641D0
 * Name: StartFlightAnimation
 * Kind: descriptive
 * Subsystem: Hero / Flight
 * Confidence: medium
 * Behavior: Chooses the animation of the flying hero from the flight mode
 *   and from whether he is moving, and starts it. When that animation already
 *   runs it does nothing for the looping ones; for the others it waits for the
 *   end, clears the flags of the entering, leaving and turning animations and
 *   goes back to the idle or moving animation. Starting one of the three
 *   transition animations sets its flag, and the effect in the flight record
 *   gets the new animation too.
 * Evidence: func_052B78 starts an animation of the hero with a blend time
 *   and func_084A40 reports whether the animation of a body has ended. The
 *   mode, the speed and the three flags are fields of the record D_00288208,
 *   and func_1473D8 passes the animation to its effect. The names of the modes
 *   and of the flags are assumed.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x0641D0; 13 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x0641D0 */
struct Flight {
    char pad000[0x16C];
    void *effect;
    char pad170[0x28];
    float speed;
    char pad19C[0x1A];
    unsigned char mode;
    char pad1B7[1];
    unsigned char entering;
    unsigned char leaving;
    unsigned char turning;
};

struct Moby;

struct Hero {
    char pad000[0x36C];
    int animation;
    char pad370[0x22C];
    struct Moby *body;
};

extern struct Flight D_00288208;
extern int func_084A40(struct Moby *moby, int flag);
extern int func_052B78(struct Hero *hero, unsigned int animation, float blend, int c, int d, float start);
extern void func_1473D8(void *effect, int animation);

static __inline__ int CurrentAnimation(struct Hero *hero)
{
    return hero->animation;
}

void func_0641D0(struct Hero *hero)
{
    int moving;
    int animation;
    long current;

    if (hero == 0) {
        return;
    }
    moving = D_00288208.speed > 0.0f;
    animation = 20;
    if (D_00288208.mode != 0) {
        current = hero->animation;
        switch (D_00288208.mode) {
        case 1:
            animation = 50;
            break;
        case 2:
            animation = 48;
            break;
        case 3:
            animation = 61;
            break;
        case 4:
            animation = 47;
            break;
        case 5:
            animation = 5;
            break;
        default:
            goto compare;
        }
        current = CurrentAnimation(hero);
    } else {
        D_00288208.entering = 0;
        D_00288208.leaving = 0;
        D_00288208.turning = 0;
        if (moving)
            animation = 44;
        current = CurrentAnimation(hero);
    }
compare:
    if (animation == current) {
        if (animation == 20 || animation == 44 || animation == 5 || animation == 47 || animation == 48)
            return;
        if (func_084A40(hero->body, 0) == 0)
            return;
        if (hero->animation == 42) {
            D_00288208.entering = 0;
            D_00288208.leaving = 0;
        } else if (hero->animation == 45) {
            D_00288208.entering = 0;
        } else if (hero->animation == 46) {
            D_00288208.leaving = 0;
        }
        animation = 20;
        if (moving)
            animation = 44;
    }
    switch (animation) {
    case 45:
        func_052B78(hero, 45, 0.125f, 0, 1, 0.0f);
        D_00288208.leaving = 1;
        break;
    case 46:
        func_052B78(hero, 46, 0.125f, 0, 1, 0.0f);
        D_00288208.entering = 1;
        break;
    case 42:
        func_052B78(hero, 42, 0.125f, 0, 1, 0.0f);
        D_00288208.turning = 1;
        break;
    case 5:
        func_052B78(hero, 5, 0.125f, 0, 1, 0.0f);
        break;
    case 20:
        func_052B78(hero, 20, 0.2f, 0, 1, 0.0f);
        break;
    default:
        func_052B78(hero, animation, 0.2f, 1, 0, 0.0f);
        break;
    }
    if (D_00288208.effect != 0) {
        func_1473D8(D_00288208.effect, animation);
    }
}
