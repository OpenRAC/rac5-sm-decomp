/* RAC5 role
 * Symbol: func_10F1A0
 * Name: ParseConfigString
 * Kind: descriptive
 * Subsystem: Config / Parser
 * Confidence: high
 * Behavior: Copies a text with its end mark into new memory and stores the
 *   address. Returns 1, or 0 when there is no memory. The context argument is
 *   not read.
 * Evidence: func_105D70 allocates the memory and gets the file name
 *   D_002065D8, SHARED/Config/config.cpp, and the line 411. FRONTEND:0x01D5A0,
 *   which fills one configuration entry, calls it for entries of type 4 and
 *   for each element of type 9 and gives every converter its context as an
 *   argument.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x10F1A0; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x10F1A0 */
extern char D_002065D8[];
extern void *func_105D70(int size, int z, char *file, int line);
extern unsigned int strlen(const char *s);
extern void *memcpy(void *d, const void *s, unsigned int n);

int func_10F1A0(const char *src, void **out, int context)
{
    int n;
    void *p;

    n = strlen(src) + 1;
    p = func_105D70(n, 0, D_002065D8, 0x19B);
    if (p == 0) {
        return 0;
    }
    memcpy(p, src, n);
    *out = p;
    return 1;
}
