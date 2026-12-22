/* RAC5 role
 * Symbol: func_047D30
 * Name: ReleaseAttachedModels
 * Kind: inferred
 * Subsystem: Multiplayer / Players
 * Confidence: medium
 * Behavior: Detaches the model at 0x59C of a player record with func_069530
 *   when it is set, then shuts down the object at 0xDA4 with func_06F008 and
 *   clears that pointer.
 * Evidence: func_069530 detaches a record, clears it and lowers a count.
 *   What the second object is has not been established.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x047D30; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x047D30 */
extern void func_069530(void *);
extern void func_06F008(void *, int);

void func_047D30(char *context)
{
    void *first = *(void **)(context + 0x59C);
    void *second;

    if (first != 0)
        func_069530(first);

    second = *(void **)(context + 0xDA4);
    if (second != 0) {
        func_06F008(second, 1);
        *(void **)(context + 0xDA4) = 0;
    }
}
