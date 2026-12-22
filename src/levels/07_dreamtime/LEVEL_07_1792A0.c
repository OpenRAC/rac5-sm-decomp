/* RAC5 role
 * Symbol: func_1792A0
 * Name: UpdateExplodeSprout
 * Kind: descriptive
 * Subsystem: Moby / ExplodeSprout
 * Confidence: high
 * Behavior: Updates the exploding sprout: waits for each animation and steps
 *   through its five states.
 * Evidence: It is the registered update callback of the class ExplodeSprout
 *   (config/levels/class_callbacks.tsv). It calls func_1C9708
 *   (UpdateTargetPresenceTimer). Its case table has 5 entries. The meaning of
 *   the single states is read from the called functions only.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x1792A0; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x1792A0 */
struct Hook {
    int value;
    char pad04[0x10];
    struct Hook *other;
};

struct Animation {
    char pad00[8];
    float speed;
};

struct Vars {
    int target;
};

struct Moby {
    char pad00[0x45];
    unsigned char state;
    char pad46[2];
    struct Animation *animation;
    char pad4C[8];
    struct Vars *vars;
    struct Hook *data;
    char pad5C[0x18];
    unsigned short sound;
};

extern unsigned short D_0021BD9C;
extern int func_07EC38(struct Moby *moby, int arg);
extern int func_1C9708(struct Moby *moby, int target);
extern void func_07EE90(struct Moby *moby, int animation, int c, int d, float e, float f);
extern void func_07ECC0(struct Moby *moby, int animation, float c);
extern void func_07E7F0(struct Moby *moby, int now);

void func_1792A0(struct Moby *moby)
{
    struct Vars *vars = moby->vars;
    struct Hook *data = moby->data;

    switch (moby->state) {
    case 0:
        if (func_07EC38(moby, 0) != 0) {
            moby->animation->speed = 1.0f;
            moby->state = 1;
        }
    case 1:
        if (func_1C9708(moby, vars->target) != 0) {
            moby->state = 4;
            func_07EE90(moby, 4, 0, 1, 0.15f, 0.0f);
        }
        break;
    case 2:
        if (func_07EC38(moby, 0) != 0) {
            moby->sound = D_0021BD9C;
            moby->state = 3;
            func_07ECC0(moby, 3, 0.0f);
        }
        break;
    case 3:
        if (func_07EC38(moby, 0) != 0) {
            moby->sound = D_0021BD9C;
            moby->state = 1;
        }
        break;
    case 4:
        if (func_07EC38(moby, 0) != 0) {
            if (data->other != 0) {
                data->other->value = data->value;
                if (data->value != 0) {
                    ((struct Hook *)data->value)->other = data->other;
                }
                data->other = 0;
            }
            func_07E7F0(moby, 1);
        }
        break;
    }
}
