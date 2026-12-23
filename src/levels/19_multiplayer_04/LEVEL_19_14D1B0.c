/* RAC5 role
 * Symbol: func_14D1B0
 * Name: ReturnFlagHome
 * Kind: descriptive
 * Subsystem: Multiplayer / Capture the flag
 * Confidence: high
 * Behavior: Sends a team flag back to its base. A given actor is credited
 *   for it, and when asked each of the two players gets the message for the
 *   team of the flag. The actor is stored as the flag's owner, the matrix of
 *   the base is copied, the flag is moved 1.1 units along its second axis, its
 *   state byte is cleared and flag bit 0x20 is removed.
 * Evidence: The accepted caller LEVEL_16:0x14FE30 is the flag update and
 *   uses this function for a flag that goes home. The two texts D_001D4B88 and
 *   D_001D4BA0 are mp59_blue_flag_returned and mp58_red_flag_returned, and
 *   func_117D60 increases a counter of the actor.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x14D1B0; 4 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x14D1B0 */
struct Actor;

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 rows[4];
} Matrix;

typedef struct {
    Matrix *matrix;
} Anchor;

typedef struct {
    struct Actor *owner;
    int team;
} State;

typedef struct {
    Matrix matrix;
    char pad40[5];
    unsigned char mode;
    char pad46[0xE];
    Anchor *anchor;
    State *state;
    char pad5C[8];
    int flags;
} Object;

extern char D_001D4B88[];
extern char D_001D4BA0[];
extern void func_117D60(struct Actor *actor);
extern void func_0A7820(int index, int previous, int id);

#define SHOW_HINT(index, previous, id) do { func_0A7820((index), (int)(previous), (id)); } while (0) /* FAKEMATCH: the do { } while (0) of this macro, which holds a single statement, only steers the compiler; without it the code is 4 bytes shorter */

static __inline__ void Copy16(float *d, const float *s)
{
    d[8] = s[8];
    d[9] = s[9];
    d[10] = s[10];
    d[11] = s[11];
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = s[3];
    d[4] = s[4];
    d[5] = s[5];
    d[6] = s[6];
    d[7] = s[7];
    d[12] = s[12];
    d[13] = s[13];
    d[14] = s[14];
    d[15] = s[15];
}

static __inline__ void Advance(Vec4 *position, const Vec4 *direction, float distance)
{
    position->x += direction->x * distance;
    position->y += direction->y * distance;
    position->z += direction->z * distance;
}

void func_14D1B0(Object *object, struct Actor *actor, int announce)
{
    State *state = object->state;
    Anchor *anchor = object->anchor;
    int player;

    if (actor)
        func_117D60(actor);
    if (announce) {
        for (player = 0; player < 2; player++) {
            if (state->team)
                SHOW_HINT(player, D_001D4B88, 0x69C);
            else
                SHOW_HINT(player, D_001D4BA0, 0x69B);
        }
    }
    state->owner = actor;
    Copy16(&object->matrix.rows[0].x, &anchor->matrix->rows[0].x);
    Advance(&object->matrix.rows[3], &object->matrix.rows[1], 1.1f);
    object->mode = 0;
    object->flags &= ~0x20;
}
