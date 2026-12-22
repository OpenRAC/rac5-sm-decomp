/* RAC5 role
 * Symbol: func_15FED8
 * Name: GrindrailLock_update
 * Kind: descriptive
 * Subsystem: Actors / Grind rail lock
 * Confidence: high
 * Behavior: Runs the lock's four modes each frame. In mode 0 it shows a
 *   prompt while the hero is inside the entry volume and, when button bit
 *   0x1000 is set, saves the hero's matrix, places him at the lock and enters
 *   mode 1; without the required item it shows another message. Mode 1 waits
 *   for func_046C18, notifies the attached objects and hands the hero to the
 *   rail path, mode 2 waits until he enters the exit volume, and mode 3 counts
 *   30 ticks down, releases him, reports the checkpoint and returns to mode 0.
 * Evidence: The class callback table names this function
 *   GrindrailLock::update. The entry and exit volumes are tested by
 *   func_07E278 against the hero's position in D_00201040, the item check is
 *   func_022CA0 with category 0x14, and func_1602E8 restores the saved matrix;
 *   the meaning of the hero field at 0x96C is still unknown.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x15FED8; 7 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x15FED8 */
typedef struct Object Object;

typedef struct {
    float x, y, z, w;
} V4;

typedef struct {
    V4 right, up, forward, position;
} Matrix;

typedef struct {
    Matrix matrix;
    char pad040[0xC0];
    unsigned short state;
    char pad102[0x85E];
    unsigned long flags960;
    char pad968[4];
    float f96C;
    float f970;
} Hero;

typedef struct {
    char pad00[0x45];
    unsigned char count;
    char pad46[0xE];
    void **objects;
} Group;

typedef struct {
    void *entry;
    void *exit;
    void *path;
    unsigned char checkpoint;
    char pad0D[3];
    Group *group;
} Settings;

typedef struct {
    char pad00[8];
    Matrix saved;
    float saved_f96C;
    int mode;
    unsigned char active;
    char pad51[3];
    float timer;
} State;

struct Object {
    char pad00[0x45];
    unsigned char ready;
    char pad46[0xE];
    Settings *settings;
    State *state;
};

extern Hero D_00201040;
extern float D_001F06E8[];

extern void func_1602E8(Object *o);
extern void func_0351D8(Hero *hero, float seconds);
extern int func_046C18(Hero *hero);
extern void func_076D68(void *object, int notify);
extern void func_017D50(unsigned char value);
extern void func_046C50(Hero *hero, void *path);
extern int func_07E278(void *volume, V4 *point);
extern int func_035328(Hero *hero);
extern void func_055448(void);
extern void func_081088(unsigned int value);
extern void func_0552A8(void);
extern void func_09F878(int index, unsigned int value, unsigned char first, unsigned char second, unsigned char third, int extra);
extern void func_024E78(int offset, unsigned short value, unsigned char index);
extern int func_022CA0(int category, int selector);
extern char *func_127FB0(int key);
extern void func_0AED38(void *a, void *text, void *c, void *d);
extern int func_081228(int player);
extern int func_0641D0(Hero *hero);
extern void func_064090(Hero *hero, int flag);
extern void func_11BA10(float *out, Object *matrix, float *point);
extern void func_046AE0(Hero *hero, float *point);
extern void func_034530(Hero *hero);
extern void func_081308(int player, unsigned int buttons);
extern void func_0D08A8(int mode, char *text, char *first_option, char *second_option);

static __inline__ void CopyMatrix(Matrix *d, Matrix *s)
{
    d->forward.x = s->forward.x;
    d->forward.y = s->forward.y;
    d->forward.z = s->forward.z;
    d->forward.w = s->forward.w;
    d->right.x = s->right.x;
    d->right.y = s->right.y;
    d->right.z = s->right.z;
    d->right.w = s->right.w;
    d->up.x = s->up.x;
    d->up.y = s->up.y;
    d->up.z = s->up.z;
    d->up.w = s->up.w;
    d->position.x = s->position.x;
    d->position.y = s->position.y;
    d->position.z = s->position.z;
    d->position.w = s->position.w;
}

void func_15FED8(Object *o)
{
    Hero *hero = &D_00201040;
    V4 *position = &hero->matrix.position;
    Settings *settings = o->settings;
    State *state = o->state;
    float point[4];

    if (o->ready == 0) {
        if (state->mode == 2)
            func_1602E8(o);
        state->mode = 0;
        o->ready = 1;
    }
    switch (state->mode) {
    case 1:
        func_0351D8(hero, 2.0f);
        if (func_046C18(hero)) {
            Group *group;

            state->mode = 2;
            group = settings->group;
            if (group != 0) {
                int count = group->count;
                int i;
                void **slot;

                for (i = 0; i < count; i++) {
                    slot = &group->objects[i];
                    func_076D68(*slot, 1);
                }
            }
            func_017D50(0);
            state->saved_f96C = hero->f96C;
            hero->f96C = hero->f970;
            func_046C50(hero, settings->path);
        } else if (hero->state != 0x4B && hero->state != 0x4C) {
            state->mode = 0;
        }
        break;
    case 2:
        if (func_07E278(settings->exit, position) && !func_035328(hero)) {
            state->mode = 3;
            state->timer = 30.0f;
            func_055448();
            func_081088(0);
        } else {
            func_0552A8();
            break;
        }
        /* fall through */
    case 3:
        func_0552A8();
        if (state->timer <= 22.0f)
            func_09F878(0, 0xFFFFFF70, 0x14, 0x20, 2, 0);
        if (state->timer <= 0.0f) {
            func_1602E8(o);
            state->active = 0;
            func_024E78(0x4E, 1, settings->checkpoint);
            state->mode = 0;
        }
        state->timer -= 1.0f;
        break;
    case 0:
        if (func_07E278(settings->entry, position) && !func_035328(hero)) {
            if (func_022CA0(0x14, -1)) {
                unsigned int buttons;

                func_0AED38(0, func_127FB0(0x291), 0, 0);
                buttons = func_081228(2);
                if ((buttons & 0x1000) && ((hero->flags960 & 0x200000000UL) || func_0641D0(hero))) {
                    if (func_0641D0(hero))
                        func_064090(hero, 0);
                    CopyMatrix(&state->saved, &hero->matrix);
                    func_11BA10(point, o, D_001F06E8);
                    func_046AE0(hero, point);
                    func_0351D8(hero, 2.0f);
                    func_034530(hero);
                    func_081308(2, buttons & ~0x1000);
                    state->mode = 1;
                }
            } else {
                func_0D08A8(0, func_127FB0(0x293), 0, 0);
            }
        }
        break;
    default:
        state->mode = 0;
        break;
    }
}
