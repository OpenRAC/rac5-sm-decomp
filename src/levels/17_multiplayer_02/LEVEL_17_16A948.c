/* RAC5 role
 * Symbol: func_16A948
 * Name: ExplodeSpawnBuilding
 * Kind: descriptive
 * Subsystem: Moby classes / SpawnBuilding
 * Confidence: high
 * Behavior: Plays the destruction of a spawn building. The first kind throws
 *   three debris pieces, starts an explosion at its matrix and a second one 7
 *   units higher, and tells both players that the blue or the red generator is
 *   lost. Other kinds throw nine debris pieces and start one explosion 3 units
 *   above the building. At the end the explosion sound is played at the
 *   position of the building when it is loaded.
 * Evidence: The caller LEVEL_17:0x16A650 is the damage handler of the
 *   SpawnBuilding class and calls it when the health runs out. func_16B390
 *   spawns one debris piece of a kind, and the strings at D_001C9638 and
 *   D_001C9650 are mp37_blue_generator and mp36_red_generator. func_0629F8
 *   starts an effect from a record and a color table; its details are not
 *   established.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x16A948; one complete USA placement
 */

/* LEVEL_17.REL:0x16A948 */
typedef struct {
    float x, y, z, w;
} Vec4;

typedef struct {
    Vec4 x;
    Vec4 y;
    Vec4 z;
    Vec4 w;
} Matrix;

typedef struct {
    int blue;
    char pad04[0x18];
    unsigned char kind;
} State;

typedef struct {
    Matrix matrix;
    char pad40[0x18];
    State *state;
} Building;

struct GDE_Sound;

extern const unsigned char D_001C96D0[];
extern const unsigned char D_001C96D8[];
extern char D_001C9638[];
extern char D_001C9650[];
extern char D_002D6C28[];
extern char D_002D6CC8[];
extern char D_001B73E0[];
extern struct GDE_Sound *D_001B1814;
extern unsigned int D_001950E4;

extern void func_16B390(void *source, unsigned char kind, unsigned char owner);
extern void func_0629F8(void *place, char *effect, char *color);
extern void func_0A7488(int player, int sound, int text);
extern int SND_PlayPositionalSound(struct GDE_Sound *sound, const Vec4 *position, float delay, void *link, unsigned int flags)
    __asm__("SND_PlayPositionalSound__FP9GDE_SoundPC4VEC3fPP14SND_PositionalUi");

/* Plays a team sound and shows its text on the hint line of one player. */
#define SHOW_HINT(player, sound, text) do { func_0A7488((player), (int)(sound), (text)); } while (0) /* FAKEMATCH: the do { } while (0) of this macro, which holds a single statement, only steers the compiler; without it 18 of 166 words differ */

static __inline__ void CopyMatrix(Matrix *d, const Matrix *s)
{
    d->z.x = s->z.x;
    d->z.y = s->z.y;
    d->z.z = s->z.z;
    d->z.w = s->z.w;
    d->x.x = s->x.x;
    d->x.y = s->x.y;
    d->x.z = s->x.z;
    d->x.w = s->x.w;
    d->y.x = s->y.x;
    d->y.y = s->y.y;
    d->y.z = s->y.z;
    d->y.w = s->y.w;
    d->w.x = s->w.x;
    d->w.y = s->w.y;
    d->w.z = s->w.z;
    d->w.w = s->w.w;
}

void func_16A948(Building *building)
{
    State *state = building->state;
    Matrix place;
    unsigned int i;
    int player;

    if (state->kind == 0) {
        for (i = 0; i < 3; i++) {
            func_16B390(building, D_001C96D0[i], 0x40);
        }
        func_0629F8(building, D_002D6C28, D_001B73E0);
        CopyMatrix(&place, &building->matrix);
        place.w.y += 7.0f;
        func_0629F8(&place, D_002D6C28, D_001B73E0);
        for (player = 0; player < 2; player++) {
            if (state->blue != 0) {
                SHOW_HINT(player, D_001C9638, 0x689);
            } else {
                SHOW_HINT(player, D_001C9650, 0x688);
            }
        }
    } else {
        for (i = 0; i < 9; i++) {
            func_16B390(building, D_001C96D8[i], 0x40);
        }
        CopyMatrix(&place, &building->matrix);
        place.w.y += 3.0f;
        func_0629F8(&place, D_002D6CC8, D_001B73E0);
    }
    if (D_001B1814 != 0) {
        SND_PlayPositionalSound(D_001B1814, &building->matrix.w, 0.0f, 0, D_001950E4);
    }
}
