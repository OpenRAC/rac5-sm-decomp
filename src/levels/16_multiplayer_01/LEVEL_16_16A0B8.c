/* RAC5 role
 * Symbol: func_16A0B8
 * Name: UpdatePowerCellSpawner
 * Kind: descriptive
 * Subsystem: Moby / PowerCellSpawner
 * Confidence: high
 * Behavior: Updates a power cell spawner: finds its player, raises the cell
 *   while the player charges it, launches it and lets the pad sink back.
 * Evidence: It is the registered update callback of the class
 *   PowerCellSpawner (config/levels/class_callbacks.tsv). Its case table has 5
 *   entries. The meaning of the single states is read from the called
 *   functions only.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x16A0B8; one complete USA placement
 */

/* LEVEL_16.REL:0x16A0B8 */
struct Class {
    char pad00[0x24];
    unsigned int id;
    char pad28[0x1C];
};

struct Level {
    char pad00[0x34];
    struct Class *classes;
    unsigned int count;
};

struct Vars {
    struct Moby *player;
};

struct Data {
    char *charger;
    char pad04[8];
    struct Moby *cell;
    float height;
    float position;
    float velocity;
};

struct Moby {
    char pad00[0x30];
    float x;
    float y;
    float z;
    char pad3C[9];
    unsigned char state;
    char pad46[0xE];
    struct Vars *vars;
    struct Data *data;
    char pad5C[0x14];
    float timer;
};

struct Spring {
    float stiffness;
    float damping;
    float limit;
};

extern struct Level *D_001B48A0;
extern const float D_0019AD24;
extern struct Spring D_001D6C80;
extern void func_16A568(struct Moby *moby, unsigned char state);
extern struct Moby *func_112CE8(int index);
extern struct Moby *func_037C60(struct Moby *moby);
extern void func_16A428(struct Moby *moby, struct Moby *charger);
extern int func_037C50(char *charger);
extern float func_037CB0(char *charger);
extern int func_0752D0(struct Class *type);
extern void func_136178(struct Moby *player);

static inline struct Class *FindClass(unsigned int id)
{
    unsigned int i;

    for (i = 0; i < D_001B48A0->count; i++) {
        if (D_001B48A0->classes[i].id == id) {
            return &D_001B48A0->classes[i];
        }
    }
    return 0;
}

static inline int *Minimum(int *a, int *b)
{
    return *a < *b ? a : b;
}

static inline void MoveSpring(float *position, float *velocity, float target, float stiffness, float damping, float limit, int steps)
{
    float speed;

    if (steps > 0) {
        do {
            speed = (target - *position) * stiffness - *velocity * damping;
            *velocity = speed;
            if (limit < speed) {
                *velocity = limit;
            } else if (speed < -limit) {
                *velocity = -limit;
            }
            steps--;
            *position = *position + *velocity;
        } while (steps != 0);
    }
}

void func_16A0B8(struct Moby *moby, float step)
{
    struct Vars *vars = moby->vars;
    struct Data *data = moby->data;
    unsigned char state = moby->state;
    unsigned char playerState = vars->player->state;
    struct Moby *charger;
    float amount;
    float height;
    float drop;
    int steps;
    int limit;
    unsigned int i;

    if (data->cell != 0 && state != 2 && playerState == 2) {
        func_16A568(moby, 2);
    }
    switch (moby->state) {
    case 0:
        for (i = 0; i < 2; i++) {
            charger = func_112CE8(i);
            if (charger != 0 && func_037C60(charger) == vars->player) {
                func_16A428(moby, charger);
                break;
            }
        }
        break;
    case 1:
        if (func_037C50(data->charger) != 0 || playerState == 2) {
            if (playerState != 2) {
                amount = func_037CB0(data->charger);
            } else {
                amount = 1.0f;
            }
            if (amount == 1.0f) {
                func_16A568(moby, 2);
            } else {
                height = amount * 2.15f;
                if (height != data->height) {
                    data->cell->y += height - data->height;
                    data->height = height;
                }
            }
        } else {
            func_16A568(moby, 3);
        }
        break;
    case 2:
        if (data->cell->state != 2 && vars->player->timer <= 0.0f) {
            if (func_0752D0(FindClass(0x4384E09E)) != 0) {
                func_136178(vars->player);
                data->cell = 0;
                func_16A568(moby, 0);
            }
        }
        break;
    case 3:
        limit = 2;
        steps = (int)(D_0019AD24 * 59.998802f);
        MoveSpring(&data->position, &data->velocity, 1.0f, D_001D6C80.stiffness, D_001D6C80.damping, D_001D6C80.limit, *Minimum(&steps, &limit));
        drop = data->position * step;
        data->height -= drop;
        if (data->height <= 0.0f) {
            func_16A568(moby, 0);
        } else {
            data->cell->y -= drop;
        }
        break;
    case 4:
        func_16A568(moby, 0);
        break;
    }
}
