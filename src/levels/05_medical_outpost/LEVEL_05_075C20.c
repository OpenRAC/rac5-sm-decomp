/* RAC5 role
 * Symbol: func_075C20
 * Name: GetReplacedCallback
 * Kind: descriptive
 * Subsystem: Objects / Status effects
 * Confidence: medium
 * Behavior: Tells which update callback a status effect has replaced. The
 *   given callback is compared with those of three effects; for a match the
 *   callback that the effect stored for the object is returned, otherwise 0.
 * Evidence: func_073430, func_075518 and func_074438 look an object up in
 *   the table of one effect and return the stored word. LEVEL_01:0x079568
 *   follows the chain of callbacks of an object with it. func_075580 draws
 *   sparkles on the bones of an object; the other two effects are not
 *   described yet.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x075C20; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x075C20 */
extern void func_073AE0(void *object);
extern void func_075580(void *object);
extern void func_074238(void);
extern int func_073430(void *key);
extern int func_075518(void *key);
extern int func_074438(void *key);

int func_075C20(void *key, int target)
{
    if (target == (int)(void *)func_073AE0) {
        return func_073430(key);
    }
    if (target == (int)(void *)func_075580) {
        return func_075518(key);
    }
    if (target == (int)(void *)func_074238) {
        return func_074438(key);
    }
    return 0;
}
