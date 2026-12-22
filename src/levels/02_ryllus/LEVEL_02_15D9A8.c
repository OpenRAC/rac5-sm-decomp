/* RAC5 role
 * Symbol: func_15D9A8
 * Name: UpdateBotFlinger
 * Kind: descriptive
 * Subsystem: Moby / BotFlinger
 * Confidence: high
 * Behavior: Updates the bot flinger: clears the hero's launch flag, then
 *   runs the handler of the current state.
 * Evidence: It is the registered update callback of the class BotFlinger
 *   (config/levels/class_callbacks.tsv). It calls func_036A38
 *   (CheckLinkedPairState). Its case table has 7 entries. The meaning of the
 *   single states is read from the called functions only.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x15D9A8; one complete USA placement
 */

/* LEVEL_02.REL:0x15D9A8 */
struct Vars {
    char pad00[0xC2];
    unsigned char launched;
};

struct Moby {
    char pad00[0x45];
    unsigned char state;
    char pad46[0xE];
    struct Vars *vars;
};

extern int D_0024CFD4;
extern void func_15DAD8(struct Moby *moby);
extern void func_15DBE0(struct Moby *moby);
extern void func_15DC30(struct Moby *moby);
extern void func_041038(int arg);
extern void func_15F1A8(struct Moby *moby);
extern int func_036A38(struct Moby *moby);
extern void func_15D640(struct Moby *moby, unsigned char state);
extern void func_15DD28(struct Moby *moby);
extern void func_15DDC8(struct Moby *moby);
extern void func_15DEC8(struct Moby *moby);

void func_15D9A8(struct Moby *moby)
{
    int result;

    moby->vars->launched = 0;
    if (moby->state != 0) {
        D_0024CFD4 = 15;
    }
    switch (moby->state) {
    case 0:
        func_15DAD8(moby);
        break;
    case 1:
        func_15DBE0(moby);
        break;
    case 2:
        func_15DC30(moby);
        break;
    case 3:
        func_041038(0);
        func_15F1A8(moby);
        result = func_036A38(moby);
        if (result == 0) {
            func_15D640(moby, 2);
        } else if (result == 1) {
            func_15D640(moby, 4);
        }
        break;
    case 4:
        func_15DD28(moby);
        break;
    case 5:
        func_15DDC8(moby);
        break;
    case 6:
        func_15DEC8(moby);
        break;
    }
}
