/* RAC5 role
 * Symbol: func_048D50
 * Name: ReleaseAttachedModels
 * Kind: inferred
 * Subsystem: Multiplayer / Players
 * Confidence: medium
 * Behavior: Detaches the model at 0x59C of a player record with func_06A4A0
 *   when it is set, then shuts down the object at 0xDA4 with func_06FF78 and
 *   clears that pointer.
 * Evidence: func_06A4A0 detaches a record, clears it and lowers a count.
 *   What the second object is has not been established.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x048D50; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x048D50 */
extern void func_06A4A0(void *);
extern void func_06FF78(void *, int);

void func_048D50(char *context)
{
    void *first = *(void **)(context + 0x59C);
    void *second;

    if (first != 0)
        func_06A4A0(first);

    second = *(void **)(context + 0xDA4);
    if (second != 0) {
        func_06FF78(second, 1);
        *(void **)(context + 0xDA4) = 0;
    }
}
