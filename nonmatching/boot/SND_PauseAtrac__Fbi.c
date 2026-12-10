/* USA SCUS_976.15 boot: SND_PauseAtrac__Fbi, 0x01E92910.
 * Observed body: 168 bytes; it fills its interval.
 * Measured 9 December 2026: EXACT, 168/168 bytes, 42/42 words equal
 * (relocations masked) with the pinned route, -O2 -G0, default GNU
 * assembler, no extra flags.
 * Not yet gated in a complete-program link.
 * Takes the pause lock when nobody holds it; if another caller holds it,
 * refuses and returns 0 (when the same caller holds it, nothing is
 * stored). When unpausing it then releases the lock. It sets or clears the
 * paused byte of both streamed-music instances that are playing and
 * returns 1.
 * The key was the lock test shape: "take it if free, else refuse unless it
 * is ours" (an if / else-if), not one combined refusal condition; it gives
 * retail's in-line refusal block, its jump to the epilogue and the skipped
 * store on the already-ours path.
 * The first parameter is a C++ bool in the mangled name.
 */
typedef struct {
    unsigned char bytes[0x79];
    unsigned char paused;
    unsigned char tail[2];
} ATRACInstance;

extern int atrac_pause_lock_id;
extern ATRACInstance g_AtracInstances[];
extern int SND_IsATRACPlaying__FP13ATRACInstance(ATRACInstance *instance);

int SND_PauseAtrac__Fbi(int pause, int id)
{
    ATRACInstance *instance;
    ATRACInstance *end;

    if (atrac_pause_lock_id < 0)
        atrac_pause_lock_id = id;
    else if (atrac_pause_lock_id != id)
        return 0;
    if (!pause)
        atrac_pause_lock_id = -1;
    instance = g_AtracInstances;
    end = instance + 2;
    do {
        if (SND_IsATRACPlaying__FP13ATRACInstance(instance)) {
            if (pause)
                instance->paused = 1;
            else
                instance->paused = 0;
        }
        instance++;
    } while (instance < end);
    return 1;
}
