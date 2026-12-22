/* RAC5 role
 * Symbol: func_037288
 * Name: LaunchLoadedBot
 * Kind: inferred
 * Subsystem: Moby classes / Bot flinger
 * Confidence: medium
 * Behavior: Starts the object that is loaded into a launcher: calls the
 *   second function of its class with the launcher and the velocity, then ends
 *   the two other linked objects and clears the loaded slot.
 * Evidence: func_160D80 ends a linked object. The callers are the update
 *   functions of the bot flinger and pass the launch velocity and a flight
 *   time. The name of the class function is not known.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x037288; 3 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x037288 */
void func_160D80(void *a);

void func_037288(char *a0, int a1, float f)
{
    char *s2;
    char *obj;
    char *inner;
    void (*fn)(void *, char *, int);
    int *s0;
    unsigned int s1;

    s2 = *(char **)(a0 + 0x58);
    obj = *(char **)s2;
    inner = *(char **)(obj + 0x58);
    fn = (void (*)(void *, char *, int))((void **)*(void **)inner)[1];
    s0 = (int *)(s2 + 4);
    fn(obj, a0, a1);
    s1 = 0;
    do {
        if (*s0 != 0) {
            func_160D80((void *)*s0);
        }
        s1++;
        s0++;
    } while (s1 < 2);
    *(int *)s2 = 0;
}
