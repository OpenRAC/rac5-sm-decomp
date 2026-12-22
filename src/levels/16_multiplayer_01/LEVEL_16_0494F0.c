/* RAC5 role
 * Symbol: func_0494F0
 * Name: ReleaseAttachedModels
 * Kind: inferred
 * Subsystem: Multiplayer / Players
 * Confidence: medium
 * Behavior: Detaches the model at 0x59C of a player record with func_069DF8
 *   when it is set, then shuts down the object at 0xDA4 with func_06F940 and
 *   clears that pointer.
 * Evidence: func_069DF8 detaches a record, clears it and lowers a count.
 *   What the second object is has not been established.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x0494F0; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x0494F0 */
extern void func_069DF8(void *);
extern void func_06F940(void *, int);

void func_0494F0(char *context)
{
    void *first = *(void **)(context + 0x59C);
    void *second;

    if (first != 0)
        func_069DF8(first);

    second = *(void **)(context + 0xDA4);
    if (second != 0) {
        func_06F940(second, 1);
        *(void **)(context + 0xDA4) = 0;
    }
}
