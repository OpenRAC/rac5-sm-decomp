/* RAC5 role
 * Symbol: func_0E4F40
 * Name: UpdateSpriteParticle
 * Kind: descriptive
 * Subsystem: Particles / Callbacks
 * Confidence: high
 * Behavior: Update callback of a drifting sprite particle: runs the common
 *   step and ignores whether the particle is still alive.
 * Evidence: func_0E4D50 ages, moves and fades the particle, releases it at
 *   the end and returns 0 or 1. LEVEL_01:0x0E3820 stores this function in the
 *   update slot of a new particle, and LEVEL_01:0x05BF90 calls it after it has
 *   moved its particle.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0E4F40, LEVEL_02.REL + 0x0EB8D0,
 *   LEVEL_03.REL + 0x0E4D28 and 14 more placements of this source; 20 complete
 *   USA placements share this behavior
 */

/* LEVEL_01.REL:0x0E4F40 */
typedef struct Fx Fx;

extern int func_0E4D50(Fx *effect);

void func_0E4F40(Fx *effect)
{
    func_0E4D50(effect);
}
