/* LEVEL_01:0x1413E8 -- clears a five-slot pointer list, releasing each non-null entry through a helper. */

struct ActiveParticle {
    void *record;
};

extern struct ActiveParticle D_001F6398;

void func_097840(void *a);

static inline void Release(int *slot)
{
    int p;

    do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 12 bytes shorter */
        p = slot[0];
        if (p != 0) {
            if (p == (int)D_001F6398.record) {
                D_001F6398.record = 0;
            } else {
                func_097840((void *)p);
            }
            slot[0] = 0;
        }
    } while (0);
}

void func_1413E8(char *a0)
{
    int *s0;
    unsigned int i;

    s0 = *(int **)(a0 + 0x58);
    Release(s0);
    s0 += 4;
    for (i = 0; i < 5; i++) {
        Release(s0);
        s0++;
    }
}

/* RAC5 role
 * Symbol: func_1413E8
 * Name: DeactivateAgentsLaser
 * Kind: descriptive
 * Subsystem: Objects / AgentsLaser
 * Confidence: high
 * Behavior: Deactivates an agents laser. It releases the main sprite in the
 *   first slot of its state and the five trailing sprites in the slots from
 *   0x10 on, and clears the slots.
 * Evidence: The class table names this callback AgentsLaser::deactivate.
 *   The activation at LEVEL_01:0x141128 fills the same six slots and calls
 *   this function when a sprite cannot be created. func_097840 is
 *   PAR_UnitDestroy; the particle that is being updated, in D_001F6398, is
 *   cleared there instead of released.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x1413E8; 12 complete USA placements
 *   share this behavior
 */
