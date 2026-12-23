/* RAC5 role
 * Symbol: func_01EBDD80
 * Name: BuildPfsModuleArguments
 * Kind: descriptive
 * Subsystem: Hard disk / Modules
 * Confidence: high
 * Behavior: Writes the start options -m, -o and -n with their numbers as
 *   consecutive NUL-terminated texts into a buffer and returns the length of
 *   the whole block.
 * Evidence: The function at 0x01EBDF80 calls it with 4, 10 and 40 before it
 *   loads pfs.irx. Its neighbor, the function at 0x01EBDC90, does the same
 *   with two options for hdd.irx.
 * Scope: SCUS_976.15, BOOT 0x01EBDD80, one placement
 */

/* USA boot 0x01EBDD80, 332 bytes. */
extern unsigned int strlen(const char *);
extern void *memcpy(void *, const void *, unsigned int);
extern int sprintf(char *destination, const char *format, ...);
extern const char D_01F260B0[3];   /* "-o" */
extern const char D_01F260B8[];    /* "%d" */
extern const char D_01F260C0[3];   /* "-n" */
extern const char D_01F260C8[3];   /* "-m" */

int func_01EBDD80(char *arguments, int option_m, int option_o, int option_n)
{
    char *cursor;

    memcpy(arguments, D_01F260C8, sizeof(D_01F260C8));
    cursor = arguments + (strlen(arguments) + 1);
    sprintf(cursor, D_01F260B8, option_m);
    cursor += strlen(cursor) + 1;
    memcpy(cursor, D_01F260B0, sizeof(D_01F260B0));
    cursor += strlen(cursor) + 1;
    sprintf(cursor, D_01F260B8, option_o);
    cursor += strlen(cursor) + 1;
    memcpy(cursor, D_01F260C0, sizeof(D_01F260C0));
    cursor += strlen(cursor) + 1;
    sprintf(cursor, D_01F260B8, option_n);
    cursor += strlen(cursor);
    return cursor - arguments + 1;
}
