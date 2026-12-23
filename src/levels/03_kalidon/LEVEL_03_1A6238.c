/* RAC5 role
 * Symbol: func_1A6238
 * Name: MarkOrFreeParticle
 * Kind: descriptive
 * Subsystem: Particles / Lifetime
 * Confidence: medium
 * Behavior: On the first call it sets the word at +0x30 of the particle to
 *   1. When the word is already set it frees the particle, or, when the
 *   particle is the one being updated, only clears the active particle
 *   pointer.
 * Evidence: D_0020EA18 holds the particle that is being updated and
 *   func_0975C8 is the particle destroy function. No direct caller was found,
 *   so its use as a per-frame hook is not established.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x1A6238; one complete USA placement
 */

/* LEVEL_03.REL:0x1A6238 */
typedef struct {
    char pad00[0x30];
    int marked;
} Object;

extern Object *D_0020EA18;
extern void func_0975C8(void *object);

void func_1A6238(Object *object)
{
    if (object->marked) {
        if (object) {
            if (object == D_0020EA18)
                D_0020EA18 = 0;
            else
                func_0975C8(object);
        }
    } else {
        object->marked = 1;
    }
}
