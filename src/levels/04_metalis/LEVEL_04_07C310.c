/* RAC5 role
 * Symbol: func_07C310
 * Name: GetReplacedCallback
 * Kind: descriptive
 * Subsystem: Objects / Status effects
 * Confidence: medium
 * Behavior: Tells which update callback a status effect has replaced. The
 *   given callback is compared with those of three effects; for a match the
 *   callback that the effect stored for the object is returned, otherwise 0.
 * Evidence: func_0769B8, func_07BC08 and func_077998 look an object up in
 *   the table of one effect and return the stored word. LEVEL_01:0x079568
 *   follows the chain of callbacks of an object with it. func_07BC70 draws
 *   sparkles on the bones of an object; the other two effects are not
 *   described yet.
 * Scope: SCUS_976.15, LEVEL_04.REL + 0x07C310; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_04.REL:0x07C310 */
extern void func_077068(void *object);
extern void func_07BC70(void *object);
extern void func_077798(void);
extern int func_0769B8(void *key);
extern int func_07BC08(void *key);
extern int func_077998(void *key);

int func_07C310(void *key, int target)
{
    if (target == (int)(void *)func_077068) {
        return func_0769B8(key);
    }
    if (target == (int)(void *)func_07BC70) {
        return func_07BC08(key);
    }
    if (target == (int)(void *)func_077798) {
        return func_077998(key);
    }
    return 0;
}
