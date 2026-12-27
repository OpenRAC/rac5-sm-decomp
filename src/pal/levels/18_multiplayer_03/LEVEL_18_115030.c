/* RAC5 role
 * Symbol: func_115030
 * Name: SortPlayersByViewDistance
 * Kind: descriptive
 * Subsystem: Multiplayer / Player display
 * Confidence: medium
 * Behavior: For each of the two local views it refreshes the view's player
 *   and takes the active camera or a default one. For every other player in
 *   the table it builds a segment from a point 0.7 along that player's second
 *   axis to the camera and tests it: the value at offset 0x24 of the entry
 *   rises by one 27th when the player is on the same team or nothing is hit,
 *   else it falls, limited to 0..1. The entry index and the squared distance
 *   to the camera are then collected, sorted with qsort and counted per view.
 * Evidence: func_0F94B0 stores both points and their difference, func_0F0D18
 *   returns a negative value when the segment is free, and D_002DFEE0 receives
 *   the count of each view. That the value is a visibility used for name tags
 *   or outlines is an assumption.
 * Scope: SCES_550.19, LEVEL_18.REL + 0x116268
 */

/* LEVEL_18.REL:0x116268 */
/* 30 steps of 1/25 s: what the game does in one step of its 25 a second, against the 30 of the USA release. */
#define STEP (30.0f * (1.0f / 25.0f))

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    char pad00[0x10];
    Vec3 up;
    char pad1C[0x14];
    Vec3 pos;
    char pad3C[0xC0];
    int team;
} Player;

typedef struct {
    Vec3 from;
    Vec3 to;
    Vec3 delta;
} Segment;

typedef struct {
    char pad00[0x20];
    Player *player;
    float visibility;
} Entry;

typedef struct {
    float distance;
    unsigned int index;
} SortItem;

extern Player D_001CE200;
extern Entry D_002DFE00[4];
extern SortItem D_002DFEA0[2][4];
extern unsigned int D_002DFEE0[2];

extern void *func_111AA0(int index);
extern void func_036608(Player *player);
extern Player *func_000E40(void);
extern void func_0F94B0(Vec3 *from, Vec3 *to, Segment *out);
extern int func_0F0D18(Segment *segment, int flags);
extern int func_1153B0(const void *a, const void *b);
extern void qsort(void *base, unsigned int count, unsigned int size, int (*compare)(const void *, const void *));

static inline void AddScaled(Vec3 *d, const Vec3 *a, const Vec3 *b, float k)
{
    d->x = a->x + b->x * k;
    d->y = a->y + b->y * k;
    d->z = a->z + b->z * k;
}

static inline const float *ClampRef(const float *value, const float *low, const float *high)
{
    if (*value < *low)
        return low;
    if (*high < *value)
        return high;
    return value;
}

static inline float Clamp(const float *value, float low, float high)
{
    return *ClampRef(value, &low, &high);
}

static inline float DistanceSquared(const Vec3 *a, const Vec3 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return x * x + y * y + z * z;
}

void func_115030(void)
{
    unsigned int view;
    unsigned int i;

    for (view = 0; view < 2; view++) {
        unsigned int count = 0;
        Player *self = func_111AA0(view);
        Player *camera;

        func_036608(self);
        camera = func_000E40() ? func_000E40() : &D_001CE200;
        for (i = 0; i < 4; i++) {
            Entry *entry = &D_002DFE00[i];
            Player *other = entry->player;
            Vec3 from;
            Segment segment;

            if (other == 0 || other == self)
                continue;
            AddScaled(&from, &other->pos, &other->up, 0.7f);
            func_0F94B0(&from, &camera->pos, &segment);
            if (other->team == self->team || func_0F0D18(&segment, 0) < 0)
                entry->visibility += (0.03703704f * STEP);
            else
                entry->visibility -= (0.03703704f * STEP);
            entry->visibility = Clamp(&entry->visibility, 0.0f, 1.0f);
            D_002DFEA0[view][count].distance = DistanceSquared(&camera->pos, &other->pos);
            D_002DFEA0[view][count].index = i;
            count++;
        }
        qsort(D_002DFEA0[view], count, sizeof(SortItem), func_1153B0);
        D_002DFEE0[view] = count;
    }
}
