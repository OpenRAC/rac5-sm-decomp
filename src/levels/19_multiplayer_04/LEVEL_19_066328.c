/* RAC5 role
 * Symbol: func_066328
 * Name: UpdateBurningObject
 * Kind: descriptive
 * Subsystem: Multiplayer / Status effects
 * Confidence: medium
 * Behavior: Per-frame step of an object with a timed status: calls its own
 *   update, shows fire on a random bone, tints it and counts the time down.
 *   While time is left it sends the status damage to the object's hit handler,
 *   credits a kill when the result is 3, and removes the status. It also
 *   removes it when the time ends.
 * Evidence: func_0662D8 finds the status entry and func_066180 removes it.
 *   The damage values come from the table D_001CEE28 by status number, and
 *   func_117778 gets the source, the victim and the weapon value from
 *   func_118428. The meaning of the other hit results is not established.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x066328; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x066328 */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 row[4];
} Matrix;

typedef struct Moby Moby;
typedef struct Player Player;

typedef struct {
    char pad_00[0x20];
    int (*hit)(Moby *moby, int kind, float strength, int count, const Vec4 *position, const Vec4 *direction,
               Moby *source);
} Class;

typedef struct {
    Player *player;
} State;

struct Moby {
    char pad_00[0x40];
    Class *class_data;
    char pad_44[0x14];
    State *state;
    char pad_5C[8];
    unsigned int flags;
};

typedef struct {
    Moby *moby;
    float time;
    float duration;
    void (*update)(Moby *moby);
    int weapon;
    Player *source;
    int status;
} TrackedEntry;

typedef struct {
    int rate;
    float strength;
    int kind;
    int count;
} StatusDamage;

extern StatusDamage D_001CEE28[];
extern Vec4 D_001CDF38;
extern Vec4 D_001CDF68;
extern float D_001E07B0;

extern int rand(void);
extern TrackedEntry *func_0662D8(Moby *moby);
extern void func_066180(TrackedEntry *entry);
extern unsigned int func_07D748(void);
extern float func_070080(Moby *moby, Matrix *matrix, int bone);
extern void func_0665E0(const Matrix *matrix, float scale);
extern void func_06A880(Moby *moby, unsigned int color, int dark, int flags);
extern int func_015320(Player *player, int weapon, Moby *moby, int result);
extern int func_015400(Moby *moby);
extern int func_118428(int weapon);
extern void func_117778(Player *player, Player *victim, int key, int extra);

static __inline__ int Random(int count)
{
    return count ? rand() % count : 0;
}

static __inline__ float GetStrength(const StatusDamage *damage)
{
    switch (damage->rate) {
    case 0:
        return damage->strength;
    case 1:
    case 2:
        return D_001E07B0 * damage->strength;
    }
    return damage->strength;
}

static __inline__ int Hit(Moby *moby, const StatusDamage *damage, const Vec4 *position, const Vec4 *direction,
                          Moby *source)
{
    return moby->class_data->hit(moby, damage->kind, GetStrength(damage), damage->count, position, direction,
                                 source);
}

void func_066328(Moby *moby)
{
    TrackedEntry *entry = func_0662D8(moby);
    Matrix matrix;

    if (entry->update != 0)
        entry->update(moby);
    func_070080(moby, &matrix, Random(func_07D748()));
    func_0665E0(&matrix, 1.0f);
    func_06A880(moby, 0xFF228800, 0, 0);
    entry->time -= 1.0f;
    if (entry->time == 0.0f) {
        func_066180(entry);
    } else if (!(moby->flags & 8)) {
        Moby *target = entry->moby;

        if (target->class_data != 0 && target->class_data->hit != 0) {
            int result = Hit(target, &D_001CEE28[entry->status], &D_001CDF38, &D_001CDF68, moby);

            if (entry->weapon != 0 && entry->source != 0)
                func_015320(entry->source, entry->weapon, entry->moby, result);
            if (func_015400(moby) && entry->weapon != 0 && entry->source != 0 && result == 3) {
                Player *victim = moby->state->player;

                func_117778(entry->source, victim, func_118428(entry->weapon), 0);
            }
            if (result == 3)
                func_066180(entry);
        }
    }
}
