/* RAC5 role
 * Symbol: func_076110
 * Name: GetReplacedCallback
 * Kind: descriptive
 * Subsystem: Objects / Status effects
 * Confidence: medium
 * Behavior: Tells which update callback a status effect has replaced. The
 *   given callback is compared with those of three effects; for a match the
 *   callback that the effect stored for the object is returned, otherwise 0.
 * Evidence: func_070F28, func_075A08 and func_071F08 look an object up in
 *   the table of one effect and return the stored word. LEVEL_01:0x079568
 *   follows the chain of callbacks of an object with it. func_075A70 draws
 *   sparkles on the bones of an object; the other two effects are not
 *   described yet.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x076110; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x076110 */
extern void func_0715D8(void *object);
extern void func_075A70(void *object);
extern void func_071D08(void);
extern int func_070F28(void *key);
extern int func_075A08(void *key);
extern int func_071F08(void *key);

int func_076110(void *key, int target)
{
    if (target == (int)(void *)func_0715D8) {
        return func_070F28(key);
    }
    if (target == (int)(void *)func_075A70) {
        return func_075A08(key);
    }
    if (target == (int)(void *)func_071D08) {
        return func_071F08(key);
    }
    return 0;
}
