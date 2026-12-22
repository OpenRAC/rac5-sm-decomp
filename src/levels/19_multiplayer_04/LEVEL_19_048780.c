/* RAC5 role
 * Symbol: func_048780
 * Name: ReleaseAttachedModels
 * Kind: inferred
 * Subsystem: Multiplayer / Players
 * Confidence: medium
 * Behavior: Detaches the model at 0x59C of a player record with func_069ED0
 *   when it is set, then shuts down the object at 0xDA4 with func_06F9A8 and
 *   clears that pointer.
 * Evidence: func_069ED0 detaches a record, clears it and lowers a count.
 *   What the second object is has not been established.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x048780; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x048780 */
extern void func_069ED0(void *);
extern void func_06F9A8(void *, int);

void func_048780(char *context)
{
    void *first = *(void **)(context + 0x59C);
    void *second;

    if (first != 0)
        func_069ED0(first);

    second = *(void **)(context + 0xDA4);
    if (second != 0) {
        func_06F9A8(second, 1);
        *(void **)(context + 0xDA4) = 0;
    }
}
