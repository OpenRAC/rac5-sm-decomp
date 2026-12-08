/* USA multiplayer name table insert. Pinned GNU EE links 140/140 bytes
 * with 20 differing words from +0x08 at all five placements. Keep the
 * scan of member addresses separate from the destination pointer passed
 * to strcpy. Reopen with the retail register lifetime across both scans.
 * No matching credit.
 */
typedef struct {
    char name[32];
    unsigned int id;
    char pad[4];
} Entry;
extern Entry D_002DFA80[4];
extern char *strcpy(char *, const char *);

int func_116538(unsigned int id, const char *name)
{
    unsigned int i;
    unsigned char *key;
    Entry *slot;
    int found = 0;
    key = (unsigned char *)D_002DFA80 + 32;
    for (i = 0; i < 4; ++i, key += sizeof(Entry)) {
        if (*(unsigned int *)key == id)
            return 0;
    }
    slot = D_002DFA80;
    key = (unsigned char *)D_002DFA80 + 32;
    i = 0;
    do {
        if (*(unsigned int *)key == 0) {
            *(unsigned int *)key = id;
            strcpy(slot->name, name);
            found = 1;
            break;
        }
        ++slot, key += sizeof(Entry);
    } while (++i < 4);
    return found;
}
