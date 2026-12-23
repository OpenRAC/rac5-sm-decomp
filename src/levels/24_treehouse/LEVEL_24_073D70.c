/* RAC5 role
 * Symbol: func_073D70
 * Name: GetReplacedCallback
 * Kind: descriptive
 * Subsystem: Objects / Status effects
 * Confidence: medium
 * Behavior: Tells which update callback a status effect has replaced. The
 *   given callback is compared with those of three effects; for a match the
 *   callback that the effect stored for the object is returned, otherwise 0.
 * Evidence: func_06E418, func_073668 and func_06F3F8 look an object up in
 *   the table of one effect and return the stored word. LEVEL_01:0x079568
 *   follows the chain of callbacks of an object with it. func_0736D0 draws
 *   sparkles on the bones of an object; the other two effects are not
 *   described yet.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x073D70; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x073D70 */
extern void func_06EAC8(void *object);
extern void func_0736D0(void *object);
extern void func_06F1F8(void);
extern int func_06E418(void *key);
extern int func_073668(void *key);
extern int func_06F3F8(void *key);

int func_073D70(void *key, int target)
{
    if (target == (int)(void *)func_06EAC8) {
        return func_06E418(key);
    }
    if (target == (int)(void *)func_0736D0) {
        return func_073668(key);
    }
    if (target == (int)(void *)func_06F1F8) {
        return func_06F3F8(key);
    }
    return 0;
}
