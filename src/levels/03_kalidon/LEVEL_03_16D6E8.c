/* RAC5 role
 * Symbol: func_16D6E8
 * Name: UpdateFactoryInspector
 * Kind: descriptive
 * Subsystem: Moby / FactoryInspector
 * Confidence: high
 * Behavior: Updates the factory inspector: idles for a random time, follows
 *   its path or is destroyed.
 * Evidence: It is the registered update callback of the class
 *   FactoryInspector (config/levels/class_callbacks.tsv). Its case table has 5
 *   entries. The meaning of the single states is read from the called
 *   functions only.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x16D6E8; one complete USA placement
 */

/* LEVEL_03.REL:0x16D6E8 */
struct Vars {
    char pad00[8];
    char path[4];
    char node[0x2C];
    char sight[4];
};

struct Moby {
    char pad00[0x30];
    char position[0x15];
    unsigned char state;
    char pad46[0xE];
    struct Vars *vars;
    char pad58[0x18];
    float timer;
};

extern int rand(void);
extern char D_00239F7C[];
extern float func_07CA08(struct Moby *moby, int animation);
extern int func_07C8B0(struct Moby *moby, int arg);
extern void func_07CB08(struct Moby *moby, int animation, int c, int d, float e, float f);
extern int func_16D880(struct Moby *moby);
extern float func_013728(struct Moby *moby, void *path, void *node, void *table);
extern int func_1DEA48(void *sight, struct Moby *moby, float scale);
extern void func_0EE1C8(int sound, void *position);
extern void func_07C468(struct Moby *moby, int now);

static inline float RandomRange(float low, float high)
{
    float range = high - low;

    return (float)rand() * 4.656612873077393e-10f * range + low;
}

void func_16D6E8(struct Moby *moby)
{
    struct Vars *vars = moby->vars;

    switch (moby->state) {
    case 0:
        moby->state = 1;
        moby->timer = RandomRange(0.0f, 7.0f);
        func_07CA08(moby, 1);
        break;
    case 2:
        if (func_07C8B0(moby, 0) != 0) {
            moby->timer = RandomRange(0.0f, 7.0f);
            func_07CB08(moby, 1, 0, 1, 0.3f, 0.0f);
        } else {
            func_16D880(moby);
        }
        break;
    case 3:
        func_013728(moby, vars->path, vars->node, D_00239F7C);
        break;
    case 4:
        if (func_07C8B0(moby, 0) != 0 || func_1DEA48(vars->sight, moby, 1.0f) != 0) {
            func_0EE1C8(23, moby->position);
            func_07C468(moby, 1);
        }
        break;
    case 1:
        break;
    }
}
