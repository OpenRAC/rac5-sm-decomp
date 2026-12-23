/* RAC5 role
 * Symbol: func_079400
 * Name: GetReplacedCallback
 * Kind: descriptive
 * Subsystem: Objects / Status effects
 * Confidence: medium
 * Behavior: Tells which update callback a status effect has replaced. The
 *   given callback is compared with those of three effects; for a match the
 *   callback that the effect stored for the object is returned, otherwise 0.
 * Evidence: func_0741E8, func_078CF8 and func_0751F0 look an object up in
 *   the table of one effect and return the stored word. LEVEL_01:0x079568
 *   follows the chain of callbacks of an object with it. func_078D60 draws
 *   sparkles on the bones of an object; the other two effects are not
 *   described yet.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x079400; 15 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x079400 */
extern void func_074898(void *object);
extern void func_078D60(void *object);
extern void func_074FF0(void);
extern int func_0741E8(void *key);
extern int func_078CF8(void *key);
extern int func_0751F0(void *key);

int func_079400(void *key, int target)
{
    if (target == (int)(void *)func_074898) {
        return func_0741E8(key);
    }
    if (target == (int)(void *)func_078D60) {
        return func_078CF8(key);
    }
    if (target == (int)(void *)func_074FF0) {
        return func_0751F0(key);
    }
    return 0;
}
