/* RAC5 role
 * Symbol: func_1780A8
 * Name: UpdateEnemyWave
 * Kind: descriptive
 * Subsystem: Moby / EnemyWave
 * Confidence: high
 * Behavior: Updates an enemy wave: waits until its trigger fires or the hero
 *   enters its volume, releases the enemies one by one and removes itself when
 *   all are gone.
 * Evidence: It is the registered update callback of the class EnemyWave
 *   (config/levels/class_callbacks.tsv). Its case table has 5 entries. The
 *   meaning of the single states is read from the called functions only.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x1780A8; 9 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x1780A8 */
struct Vec4 {
    float x;
    float y;
    float z;
    float w;
};

struct Moby;

struct Slot {
    struct Moby *moby;
    char pad04[0x18];
};

struct Limiter {
    struct Slot slots[12];
    char pad150[0xC];
    int waiting;
};

struct Vars {
    struct Moby *blocker;
    void *volume;
    struct Moby *trigger;
    float delay;
    float interval;
    struct Moby *limiter;
    unsigned char blockerState;
    unsigned char onDeath;
    unsigned char limit;
};

struct Wave {
    struct Moby *enemies[24];
    unsigned char count;
    char pad61[1];
    unsigned char dead;
    unsigned char triggered;
    unsigned char released;
    unsigned char releasedCount;
};

struct Moby {
    char pad00[0x45];
    unsigned char state;
    char pad46[0xE];
    struct Vars *vars;
    void *data;
    char pad5C[8];
    int flags;
};

extern int rand(void);
extern void func_07E7F0(struct Moby *moby, int notify);
extern void func_01A9F0(struct Vec4 *position);
extern int func_086800(void *volume, struct Vec4 *position);
extern void func_178460(struct Moby *moby, int first);
extern void func_178580(struct Moby *moby);
extern void func_1785E8(struct Moby *moby);
extern void func_178730(struct Wave *wave, int index);

static inline unsigned int CountBusy(struct Limiter *limiter)
{
    unsigned int count = 0;
    unsigned int i;

    for (i = 0; i < 12; i++) {
        if (limiter->slots[i].moby != 0) {
            count++;
        }
    }
    return count;
}

static inline unsigned char IsSmall(float x)
{
    if (!(__builtin_fabsf(x) <= 1e-05f)) {
        return 0;
    }
    return 1;
}

static inline float RandomUpTo(float limit)
{
    float unit = rand() * 4.656613e-10f;

    return limit * unit;
}

void func_1780A8(struct Moby *moby, float step)
{
    struct Vars *vars = moby->vars;
    struct Wave *wave = moby->data;
    struct Vec4 position;
    struct Moby *group;
    struct Limiter *limiter;
    unsigned int i;
    unsigned int mask;
    unsigned char j;
    int skip;

    switch (moby->state) {
    case 0:
        if (wave->count == 0) {
            func_07E7F0(moby, 1);
            return;
        }
        if (vars->blocker != 0) {
            if ((vars->blocker->flags & 7) != 1) {
                vars->blocker = 0;
            } else if (vars->blocker->state == vars->blockerState) {
                vars->blocker = 0;
            }
        }
        if (wave->triggered == 0) {
            if (vars->onDeath != 0) {
                wave->triggered = (vars->trigger->flags & 6) != 0;
            } else {
                wave->triggered = vars->trigger->state == 3;
            }
        }
        func_01A9F0(&position);
        group = vars->limiter;
        if (vars->blocker == 0 && (vars->volume == 0 || func_086800(vars->volume, &position) != 0) && wave->triggered != 0) {
            if (group != 0) {
                limiter = group->data;
                if ((int)(CountBusy(limiter) + limiter->waiting + wave->count) > vars->limit) {
                    return;
                }
            }
            func_178460(moby, 0);
        }
        break;
    case 1:
        vars->delay -= 0.033333335f;
        if (vars->delay <= 0.0f) {
            if (IsSmall(vars->interval)) {
                func_178580(moby);
                if (vars->limiter != 0) {
                    struct Limiter *first = vars->limiter->data;

                    first->waiting -= wave->count;
                }
            } else {
                func_1785E8(moby);
            }
        }
        break;
    case 2:
        vars->delay -= step;
        if (vars->delay <= 0.0f) {
            mask = 1;
            skip = rand() % (wave->count - wave->releasedCount);
            for (i = 0; i < wave->count; i++, mask <<= 1) {
                if ((mask & wave->released) == 0) {
                    if (skip == 0) {
                        func_178730(wave, i);
                        if (vars->limiter != 0) {
                            struct Limiter *second = vars->limiter->data;

                            second->waiting--;
                        }
                        wave->released |= mask;
                        wave->releasedCount++;
                        if (wave->releasedCount == wave->count) {
                            moby->state = 3;
                        }
                        vars->delay = RandomUpTo(vars->interval);
                        break;
                    }
                    skip--;
                }
            }
        }
    case 3:
        for (j = 0; j < wave->count; j++) {
            if ((wave->enemies[j]->flags & 6) != 0) {
                wave->dead |= 1 << j;
            }
        }
        if (wave->dead == (unsigned char)((1 << wave->count) - 1)) {
            func_07E7F0(moby, 1);
        }
    case 4:
        if (wave->count == 0) {
            func_07E7F0(moby, 1);
        }
        break;
    }
}
