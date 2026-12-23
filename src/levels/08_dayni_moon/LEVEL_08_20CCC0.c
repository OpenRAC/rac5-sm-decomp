/* RAC5 role
 * Symbol: func_20CCC0
 * Name: ReleaseTrailEffects
 * Kind: inferred
 * Subsystem: Actors / Effect ownership
 * Confidence: medium
 * Behavior: Releases up to sixteen effect units held in two arrays of eight
 *   pointers in the object's state record. A unit equal to D_0023F258 only
 *   clears that global; every other unit is passed to func_09F8E0. Each
 *   released slot is cleared and the byte at 0x8C of the state is set to zero.
 * Evidence: func_09F8E0 is the accepted particle unit destroy routine of
 *   this module. The meaning of the two groups and of D_0023F258 is inferred
 *   from the way they are cleared; the member names are descriptive.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x20CCC0; 2 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x20CCC0 */
typedef struct {
    char pad00[0x18];
    int *trails[8];
    int *sparks[8];
    char pad58[0x34];
    unsigned char active;
} State;

typedef struct {
    char pad00[0x58];
    State *state;
} Actor;

extern int *D_0023F258;
extern void func_09F8E0(int *address);

static __inline__ void Destroy(int *unit)
{
    if (unit == D_0023F258)
        D_0023F258 = 0;
    else
        func_09F8E0(unit);
}

void func_20CCC0(Actor *object)
{
    State *state = object->state;
    int **slot;
    unsigned int i;
    unsigned int j;

    for (i = 0; i < 8; i++) {
        if (state->trails[i]) {
            Destroy(state->trails[i]);
            state->trails[i] = 0;
        }
    }

    slot = state->sparks;
    for (j = 0; j < 8; slot++, j++) {
        if (state->sparks[j]) {
            Destroy(state->sparks[j]);
            state->sparks[j] = 0;
            *slot = 0;
        }
    }
    state->active = 0;
}
