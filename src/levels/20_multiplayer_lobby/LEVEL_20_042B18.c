/* RAC5 role
 * Symbol: func_042B18
 * Name: ReleaseAttachedModels
 * Kind: inferred
 * Subsystem: Multiplayer / Players
 * Confidence: medium
 * Behavior: Detaches the model at 0x59C of a player record with func_059050
 *   when it is set, then shuts down the object at 0xDA4 with func_05E948 and
 *   clears that pointer.
 * Evidence: func_059050 detaches a record, clears it and lowers a count.
 *   What the second object is has not been established.
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x042B18; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x042B18 */
extern void func_059050(void *);
extern void func_05E948(void *, int);

void func_042B18(char *context)
{
    void *first = *(void **)(context + 0x59C);
    void *second;

    if (first != 0)
        func_059050(first);

    second = *(void **)(context + 0xDA4);
    if (second != 0) {
        func_05E948(second, 1);
        *(void **)(context + 0xDA4) = 0;
    }
}
