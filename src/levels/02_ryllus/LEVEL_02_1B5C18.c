/* RAC5 role
 * Symbol: func_1B5C18
 * Name: UpdatePygmyB
 * Kind: descriptive
 * Subsystem: Moby / PygmyB
 * Confidence: high
 * Behavior: Updates a pygmy: runs the handler of the current state and
 *   requests the next one when its timer or animation is over.
 * Evidence: It is the registered update callback of the class PygmyB
 *   (config/levels/class_callbacks.tsv). It calls func_1B6E58
 *   (UpdateBoundsRegistration), func_1B7200 (UpdateAttachedObjectBounds). Its
 *   case table has 19 entries. The meaning of the single states is read from
 *   the called functions only.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1B5C18; one complete USA placement
 */

/* LEVEL_02.REL:0x1B5C18 */
struct Entry {
    char pad00[0x19];
    unsigned char alert;
    char pad1A[2];
};

struct Owner {
    char pad00[0x58];
    struct Entry *entries;
};

struct Vars {
    char pad00[8];
    char path[4];
    char node[0x40];
    struct Owner *owner;
    char pad50[0x18];
    unsigned char index;
};

struct Moby {
    char pad00[0x45];
    unsigned char state;
    char pad46[0xE];
    struct Vars *vars;
    char pad58[0x10];
    union {
        unsigned int color;
        unsigned char channel[4];
    } tint;
    char pad6C[4];
    float timer;
};

extern char D_0023D944[];
extern unsigned short D_00224318;
extern int func_1B7C28(struct Moby *moby);
extern void func_1B67C0(struct Moby *moby);
extern void func_1B6B48(struct Moby *moby);
extern void func_1B6E58(struct Moby *moby);
extern void func_1B7030(struct Moby *moby);
extern void func_1B7200(struct Moby *moby);
extern void func_1B7430(struct Moby *moby);
extern void func_1B7610(struct Moby *moby);
extern void func_1B77F0(struct Moby *moby);
extern void func_1B7948(struct Moby *moby);
extern float func_0136F0(struct Moby *moby, void *path, void *node, void *table);
extern int func_0833A0(struct Moby *moby, int flag);
extern int func_1B6650(struct Moby *moby);
extern int func_083710(struct Moby *moby);
extern int func_083760(struct Moby *moby);
extern void func_0835F8(struct Moby *moby, unsigned int animation, float blend, int c, int d, float start);
extern void func_1B5FC0(struct Moby *moby, unsigned char from, unsigned char to);
extern void func_082F58(struct Moby *moby, int notify);

static inline struct Entry *GetEntry(struct Owner *owner, int index)
{
    return &owner->entries[index];
}

static inline float FollowPath(struct Moby *moby)
{
    struct Vars *vars = moby->vars;

    return func_0136F0(moby, vars->path, vars->node, D_0023D944);
}

void func_1B5C18(struct Moby *moby)
{
    struct Vars *vars = moby->vars;
    int next;
    short alpha;

    moby->timer -= 1.0f;
    switch (moby->state) {
    case 1:
        if (func_1B7C28(moby) != 0) {
            func_1B5FC0(moby, moby->state, 4);
        } else if (GetEntry(vars->owner, vars->index)->alert == 1) {
            func_1B5FC0(moby, moby->state, 3);
        } else if (moby->timer <= 0.0f) {
            func_1B5FC0(moby, moby->state, 2);
        }
        break;
    case 2:
        func_1B67C0(moby);
        break;
    case 3:
        func_1B6B48(moby);
        break;
    case 4:
        if (moby->timer <= 0.0f) {
            func_1B5FC0(moby, moby->state, 5);
        }
        break;
    case 5:
        if (FollowPath(moby) >= 0.9f) {
            func_1B5FC0(moby, moby->state, 6);
        }
        break;
    case 6:
    case 9:
    case 15:
        if (func_0833A0(moby, 0) != 0) {
            next = func_1B6650(moby);
            func_1B5FC0(moby, moby->state, next);
        }
        break;
    case 7:
        if (func_0833A0(moby, 0) != 0) {
            func_1B5FC0(moby, moby->state, 8);
        }
        break;
    case 8:
        func_1B6E58(moby);
        break;
    case 10:
        func_1B7030(moby);
        break;
    case 11:
        func_1B7200(moby);
        break;
    case 12:
        func_1B7430(moby);
        break;
    case 13:
        func_1B7610(moby);
        break;
    case 14:
        next = func_1B6650(moby);
        if (next == 14) {
            if (func_083710(moby) != 6 && func_083760(moby) == 0) {
                func_0835F8(moby, 6, 0.15f, 0, 1, 0.0f);
            }
        } else {
            func_1B5FC0(moby, moby->state, next);
        }
        break;
    case 16:
        func_1B77F0(moby);
        break;
    case 17:
        func_1B7948(moby);
        break;
    case 18:
        if (func_0833A0(moby, 0) != 0) {
            func_1B5FC0(moby, moby->state, 19);
        }
        break;
    case 19:
        alpha = moby->tint.channel[3];
        alpha -= D_00224318;
        if (alpha <= 0) {
            func_082F58(moby, 1);
        } else {
            moby->tint.color = (alpha << 24) | 0xFFFFFF;
        }
        break;
    }
}
