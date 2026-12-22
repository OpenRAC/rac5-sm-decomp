/* RAC5 role
 * Symbol: func_1E4E30
 * Name: UpdateFlameEffect
 * Kind: inferred
 * Subsystem: Effects / Flames
 * Confidence: medium
 * Behavior: Updates a flame effect in one of four levels: level 4 when the
 *   state has an upper pair, otherwise 1 to 3 by comparing the heat with two
 *   limits. When the level changes and an effect was active, the old parts are
 *   released first. For two joints it computes a point slightly behind the
 *   joint, fires sparks there and steps the parts of that level at the joint,
 *   creating them when the level has changed. Level 4 repeats this for the
 *   upper pair of joints with the double offset. The new level is stored.
 * Evidence: func_0804F8 reads a joint position by the indices of D_00244848
 *   and D_00244850, func_1E5348 fires two sparks from the row of D_002448A0,
 *   func_1E5550 creates and steps the parts of the row of D_002448E0, and
 *   func_1E50F0 runs when the level changes. The object class is not known.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x1E4E30; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x1E4E30 */
typedef struct {
    int first;
    float y;
    int second;
} Shot;

typedef struct {
    Shot shot;
    int pad0C;
} ShotRow;

typedef struct {
    char pad00[0x2C];
    unsigned int count;
    char pad30[8];
} FlameRow;

typedef struct Part Part;

typedef struct {
    float heat;
    char pad04[0x14];
    Part *lower[8];
    Part *upper[8];
    char pad58[0x32];
    unsigned char hasUpper;
    char pad8B;
    unsigned char level;
} State;

typedef struct {
    float right[4];
    float up[4];
    float forward[4];
    float position[4];
    char pad40[0x18];
    State *state;
} Object;

typedef struct {
    char pad00[8];
    float low;
} Limits;

typedef struct {
    char pad00[4];
    Limits *limits;
} Settings;

extern const int D_00244848[2];
extern const int D_00244850[2];
extern ShotRow D_002448A0[4];
extern FlameRow D_002448E0[4];

extern void func_0804F8(void *object, float *out, int joint);
extern void func_1E50F0(Object *object);
extern void func_1E5348(char *object, float *position, Shot *shot);
extern void func_1E5550(float (*basis)[4], float *origin, Part **parts, FlameRow *row, int changed);

static __inline__ void AddScaled(float *d, const float *a, const float *b, float k)
{
    d[0] = a[0] + b[0] * k;
    d[1] = a[1] + b[1] * k;
    d[2] = a[2] + b[2] * k;
}

void func_1E4E30(Object *object, Settings *settings, float high)
{
    State *state = object->state;
    unsigned int level;
    unsigned int row;
    unsigned int i;
    Shot *shot;
    FlameRow *flame;
    int changed;
    float joint[4];
    float low[4];
    float up[4];

    if (state->hasUpper)
        level = 4;
    else if (state->heat < settings->limits->low)
        level = 1;
    else if (state->heat < high)
        level = 2;
    else
        level = 3;
    changed = level != state->level;
    if (changed && state->level != 0)
        func_1E50F0(object);
    row = level - 1;
    flame = &D_002448E0[row];
    shot = &D_002448A0[row].shot;
    for (i = 0; i < 2; i++) {
        func_0804F8(object, joint, D_00244848[i]);
        AddScaled(low, joint, object->forward, -0.025f);
        func_1E5348((char *)object, low, shot);
        func_1E5550((float (*)[4])object, joint, &state->lower[i * D_002448E0[row].count], flame, changed);
    }
    if (state->hasUpper) {
        for (i = 0; i < 2; i++) {
            func_0804F8(object, joint, D_00244850[i]);
            AddScaled(up, joint, object->forward, -0.05f);
            func_1E5348((char *)object, up, shot);
            func_1E5550((float (*)[4])object, joint, &state->upper[i * D_002448E0[row].count], flame, changed);
        }
    }
    state->level = level;
}
