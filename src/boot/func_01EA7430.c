/* RAC5 role
 * Symbol: func_01EA7430
 * Name: CheckSoundToken
 * Kind: descriptive
 * Subsystem: Bink / Sound
 * Confidence: medium
 * Behavior: Compares the token stored in the word before a callback record
 *   with a given token. Returns 0 when they are equal, otherwise the
 *   complement of the stored token.
 * Evidence: BinkOpen registers this function as the check of the sound
 *   callback, next to func_01EA7450 which stores the token. What the
 *   complement means to the callback library is not known.
 * Scope: SCUS_976.15, BOOT 0x01EA7430, one placement
 */

/* USA boot 0x01EA7430, 28 bytes. */
int func_01EA7430(void *state, int token)
{
    int current = ((int *)state)[-1];

    if (current != token)
        return ~current;
    return 0;
}
