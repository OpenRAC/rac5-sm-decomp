/* RAC5 role
 * Symbol: func_115C98
 * Name: RegisterPlayerName
 * Kind: inferred
 * Subsystem: Multiplayer / Name table
 * Confidence: medium
 * Behavior: Stores a name under a key in a table of four entries. Returns 0
 *   when the key is already present or when no entry is free. Otherwise it
 *   writes the key and the name to the first free entry and returns 1.
 * Evidence: An entry is free when its key is zero, and each entry has 32
 *   bytes for the name before the key. The retained match setup code passes a
 *   player slot pointer as the key and a formatted name. The last word of an
 *   entry is not used here.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x115C98; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_17.REL:0x115C98 */
typedef struct {
    char name[32];
    int key;
    int f24;
} Entry;

extern Entry D_002D0D80[4];
extern char *strcpy(char *dst, const char *src);

int func_115C98(int key, const char *name)
{
    unsigned int i;
    unsigned int j;

    for (i = 0; i < 4; i++) {
        if (D_002D0D80[i].key == key) {
            return 0;
        }
    }
    for (j = 0; j < 4; j++) {
        if (D_002D0D80[j].key == 0) {
            D_002D0D80[j].key = key;
            strcpy(D_002D0D80[j].name, name);
            return 1;
        }
    }
    return 0;
}
