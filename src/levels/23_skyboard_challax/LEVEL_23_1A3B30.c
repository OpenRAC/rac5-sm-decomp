/* RAC5 role
 * Symbol: func_1A3B30
 * Name: StopParticleSound
 * Kind: descriptive
 * Subsystem: Effects / Particle stream
 * Confidence: high
 * Behavior: Stops the positional sound of one particle record and clears the
 *   word at 0x10 of the sound before. Does nothing when the record has no
 *   sound. The second argument, the settings of the stream, is not read.
 * Evidence: SND_StopPositionalSound__FP14SND_Positionalb is called with the
 *   sound at 0x2C of the record. The callers release a particle or a whole
 *   stream and pass the settings record of the stream.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x1A3B30; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x1A3B30 */
extern void SND_StopPositionalSound__FP14SND_Positionalb(void *, int);

void func_1A3B30(char *record, void *unused)
{
    char *sound = *(char **)(record + 0x2c);
    if (sound != 0) {
        *(int *)(sound + 0x10) = 0;
        SND_StopPositionalSound__FP14SND_Positionalb(*(void **)(record + 0x2c), 1);
    }
}
