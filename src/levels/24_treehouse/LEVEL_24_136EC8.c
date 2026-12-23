/* LEVEL_24:0x136EC8 -- placement copy of LEVEL_01_1413E8.c: clears a five-slot pointer list, releasing each non-null entry through a helper. */

struct ActiveParticle {
    void *record;
};

extern struct ActiveParticle D_001C7018;

void func_090798(void *a);

static inline void Release(int *slot)
{
    int p;

    do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 12 bytes shorter */
        p = slot[0];
        if (p != 0) {
            if (p == (int)D_001C7018.record) {
                D_001C7018.record = 0;
            } else {
                func_090798((void *)p);
            }
            slot[0] = 0;
        }
    } while (0);
}

void func_136EC8(char *a0)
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
 * Symbol: func_136EC8
 * Name: DeactivateAgentsLaser
 * Kind: descriptive
 * Subsystem: Objects / AgentsLaser
 * Confidence: high
 * Behavior: Deactivates an agents laser. It releases the main sprite in the
 *   first slot of its state and the five trailing sprites in the slots from
 *   0x10 on, and clears the slots.
 * Evidence: The class table names this callback AgentsLaser::deactivate.
 *   The activation at LEVEL_01:0x141128 fills the same six slots and calls
 *   this function when a sprite cannot be created. func_090798 is
 *   PAR_UnitDestroy; the particle that is being updated, in D_001C7018, is
 *   cleared there instead of released.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x136EC8; 12 complete USA placements
 *   share this behavior
 */
