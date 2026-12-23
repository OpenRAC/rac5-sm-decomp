/* RAC5 role
 * Symbol: func_182698
 * Name: TakeBorrowedHeroDamage
 * Kind: descriptive
 * Subsystem: Moby / State
 * Confidence: medium
 * Behavior: Damage callback that replaces the one of the hero while a level
 *   object holds him. It returns 1 when no object holds him, when that object
 *   is in state 5 or when fewer than ten ticks have passed since the last hit.
 *   Otherwise it counts the hit: the first six take the damage value of the
 *   object from the hero, start a 90 tick rumble or flash and return 2, and
 *   the seventh puts the object into state 6 and returns 3. The arguments are
 *   not read.
 * Evidence: func_1816C0 stores this function in the callback slot of the
 *   hero class and keeps the holder in D_001F7754. func_0B1C28 receives the
 *   reduced hero value and func_0B1BA8 the number 90; what the second one
 *   shows is not established.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x182698; one complete USA placement
 */

/* LEVEL_06.REL:0x182698 */
struct Vec {
    float x;
    float y;
    float z;
    float w;
};

struct Vars {
    char pad00[0x35];
    unsigned char attempts;
    char pad36;
    unsigned char ticks;
    char pad38[0x7C];
    int timer;
};

struct Settings {
    char pad00[0x30];
    float damage;
};

struct Moby {
    char pad00[0x45];
    unsigned char state;
    char pad46[0xE];
    struct Vars *vars;
    struct Settings *settings;
};

struct Hero {
    char pad000[0x102];
    short mode;
    char pad104[0x868];
    float health;
};

extern struct {
    struct Moby *owner;
} D_001F7754;
extern struct Hero D_00221EC0;

extern void func_0B1C28(float value);
extern void func_0B1BA8(int value);
extern void func_1816C0(struct Moby *moby, unsigned char state);

int func_182698(struct Moby *moby, float amount, int a, int b, struct Vec *position, struct Vec *direction, struct Moby *owner)
{
    struct Moby *holder = D_001F7754.owner;
    struct Hero *hero;
    struct Vars *vars;
    struct Settings *settings;

    if (holder == 0)
        return 1;
    hero = &D_00221EC0;
    vars = holder->vars;
    settings = holder->settings;
    if (holder->state == 5)
        return 1;
    if (vars->ticks < 10)
        return 1;
    vars->ticks = 0;
    vars->attempts++;
    if (vars->attempts >= 7) {
        func_1816C0(D_001F7754.owner, 6);
        return 3;
    }
    hero->health -= settings->damage;
    func_0B1C28(hero->health);
    func_0B1BA8(90);
    vars->timer = 0;
    hero->mode = 39;
    return 2;
}
