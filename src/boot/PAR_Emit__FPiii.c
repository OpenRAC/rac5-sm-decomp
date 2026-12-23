/* RAC5 role
 * Symbol: PAR_Emit__FPiii
 * Name: PAR_Emit
 * Kind: recovered
 * Subsystem: Particles / Emission
 * Confidence: high
 * Behavior: Asks for room for a number of particles in the main group of one
 *   particle system. Stores the granted number through the first pointer and
 *   returns the address of the first new particle, or null.
 * Evidence: The boot symbol table names this address. func_01E7AC78 receives
 *   the group at offset 0x10 of the 40-byte record of the system and does the
 *   work. The emitters of the transition exhausts write their particles
 *   through the returned address.
 * Scope: SCUS_976.15, BOOT 0x01E7B030, one placement
 */

/* USA boot 0x01E7B030, 56 bytes. */
typedef struct { char b[0x28]; } tPAR_BLOCK;

extern tPAR_BLOCK par_blocks[];
extern void *func_01E7AC78(void *a, void *b, void *c, int d);

void *PAR_Emit__FPiii(void *a, int i, int d) {
    tPAR_BLOCK *b = &par_blocks[i];
    return func_01E7AC78(a, (char *)b + 0x10, b, d);
}
