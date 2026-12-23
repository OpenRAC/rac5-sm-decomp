/* RAC5 role
 * Symbol: func_01EA7450
 * Name: ServiceSoundCallback
 * Kind: descriptive
 * Subsystem: Bink / Sound
 * Confidence: high
 * Behavior: Background sound callback of a movie. Hands the decoded sound of
 *   every track to its output device when the movie has tracks, then stores
 *   the token of this call in the word before the callback record.
 * Evidence: BinkOpen registers this function as the service part of the
 *   sound callback. func_01EA4530 moves the sound, and func_01EA7430 compares
 *   the stored token.
 * Scope: SCUS_976.15, BOOT 0x01EA7450, one placement
 */

/* USA boot 0x01EA7450, 64 bytes. */
struct Bink {
    unsigned char fields00[0x2E8];
    unsigned int sound_count;
    unsigned char fields2ec[0x50];
    int sound_token;
    unsigned char sound_callback[0x40];
};

extern void func_01EA4530(struct Bink *bink);

void func_01EA7450(void *state, int token)
{
    struct Bink *bink = (struct Bink *)((unsigned char *)state - 0x340);

    if (bink->sound_count)
        func_01EA4530(bink);
    bink->sound_token = token;
}
