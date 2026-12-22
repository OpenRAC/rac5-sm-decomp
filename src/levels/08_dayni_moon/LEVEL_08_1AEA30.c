/* RAC5 role
 * Symbol: func_1AEA30
 * Name: UpdateLunaBoss
 * Kind: descriptive
 * Subsystem: Moby / LunaBoss
 * Confidence: high
 * Behavior: Updates the Luna boss: copies its visibility to the attached
 *   object, turns its three rotating pairs and runs the handler of the current
 *   state.
 * Evidence: It is the registered update callback of the class LunaBoss
 *   (config/levels/class_callbacks.tsv). Its case table has 11 entries. The
 *   meaning of the single states is read from the called functions only.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x1AEA30; one complete USA placement
 */

/* LEVEL_08.REL:0x1AEA30 */
struct Spinner {
    float x;
    float y;
    float s;
    float c;
};

struct Vars {
    char pad00[4];
    int volume;
    char pad08[8];
    struct Moby *owner;
};

struct Part {
    char pad00[0x64];
    unsigned int pad64_0 : 5;
    unsigned int hidden : 1;
    unsigned int pad64_6 : 26;
};

struct BossData {
    char pad000[0x1AC];
    struct Spinner spinners[3];
    char pad1DC[0x1BC];
    struct Part *part;
};

struct Moby {
    char pad00[0x30];
    char position[0x10];
    char pad40[5];
    unsigned char state;
    char pad46[0xE];
    struct Vars *vars;
    struct BossData *data;
    char pad5C[8];
    int flags;
};

extern struct Moby D_002843D0;
extern void func_1AE4D0(void);
extern void func_0A27A0(int id, void (*callback)(void), int c, int d);
extern int func_08C780(int volume, void *point);
extern void func_1B22A0(struct Moby *moby, int state, int next);
extern void func_0D4F40(unsigned char id);
extern void func_1B0620(struct Moby *moby);
extern void func_1B08C8(struct Moby *moby);
extern void func_1B0F90(struct Moby *moby);
extern void func_1B2168(struct Moby *moby);
extern void func_1B10F8(struct Moby *moby);
extern void func_1B1B18(struct Moby *moby);
extern void func_1B1E38(struct Moby *moby);

static inline void Rotate(struct Spinner *p)
{
    float x = p->x;
    float y = p->y;

    p->x = p->s * x - p->c * y;
    p->y = p->s * y + p->c * x;
}

static inline struct Moby *GetHero(void)
{
    return &D_002843D0;
}

void func_1AEA30(struct Moby *moby)
{
    struct BossData *data = moby->data;
    struct Vars *vars = moby->vars;
    unsigned int i;

    data->part->hidden = !((moby->flags >> 9) & 1);
    if (moby->state != 0 && vars->owner->state == 1) {
        func_0A27A0(29, func_1AE4D0, 0, 0);
    }
    for (i = 0; i < 3; i++) {
        Rotate(&data->spinners[i]);
    }
    switch (moby->state) {
    case 0:
        if (func_08C780(vars->volume, GetHero()->position) != 0) {
            func_1B22A0(moby, moby->state, 1);
        }
        break;
    case 1:
        func_0D4F40(20);
        break;
    case 2:
        func_1B0620(moby);
        break;
    case 3:
        func_1B08C8(moby);
        break;
    case 4:
        func_1B0F90(moby);
        break;
    case 6:
        func_1B2168(moby);
        break;
    case 8:
        func_1B10F8(moby);
        break;
    case 9:
        func_1B1B18(moby);
        break;
    case 10:
        func_1B1E38(moby);
        break;
    }
}
