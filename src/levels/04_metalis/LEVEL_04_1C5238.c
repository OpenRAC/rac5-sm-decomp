/* RAC5 role
 * Symbol: func_1C5238
 * Name: RequestBossState
 * Kind: inferred
 * Subsystem: Moby / Boss
 * Confidence: medium
 * Behavior: Requests a state of the boss: starts its animation and stores
 *   the state, or the state that follows the animation.
 * Evidence: Its case table has 29 entries. The meaning of the single values
 *   is not confirmed.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x1C5238; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x1C5238 */
struct Moby {
    char pad00[0x45];
    unsigned char state;
    unsigned char phase;
};

extern void func_080188(struct Moby *moby, unsigned int animation, float blend, int c, int d, float start);
extern void func_07FFB8(struct Moby *moby, float start, unsigned int animation);

void func_1C5238(struct Moby *moby, unsigned char state)
{
    switch (state) {
    case 1:
        func_080188(moby, 3, 0.1f, 0, 1, 0.0f);
        moby->phase = 0;
        moby->state = 26;
        return;
    case 2:
    case 16:
    case 17:
        func_080188(moby, 3, 0.1f, 0, 1, 0.0f);
        moby->state = state;
        return;
    case 3:
        func_080188(moby, 5, 0.1f, 0, 1, 0.0f);
        moby->state = state;
        return;
    case 27:
        func_07FFB8(moby, 0.2f, 11);
        moby->state = 28;
        return;
    case 4:
        func_080188(moby, 7, 0.1f, 0, 1, 0.0f);
        moby->state = 5;
        return;
    case 7:
        func_080188(moby, 5, 0.1f, 0, 1, 0.0f);
        moby->state = 8;
        return;
    case 29:
        func_080188(moby, 5, 0.1f, 0, 1, 0.0f);
        moby->state = 30;
        return;
    case 14:
        func_080188(moby, 5, 0.1f, 0, 1, 0.0f);
        moby->state = 15;
        return;
    case 20:
        func_080188(moby, 5, 0.1f, 0, 1, 0.0f);
        moby->state = 21;
        return;
    case 18:
        func_080188(moby, 8, 0.1f, 0, 1, 0.0f);
        moby->state = state;
        return;
    case 11:
        func_080188(moby, 13, 0.1f, 0, 1, 0.0f);
        moby->state = 12;
        return;
    }
    moby->state = state;
}
