/* RAC5 role
 * Symbol: func_0E8E38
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
 * Scope: SCUS_976.15, LEVEL_20.REL + 0x0E8E38; 5 complete USA placements
 *   share this behavior
 */

/* LEVEL_20.REL:0x0E8E38 */
typedef struct {
    char name[32];
    int key;
    int f24;
} Entry;

extern Entry D_00202FD8[4];
extern char *strcpy(char *dst, const char *src);

int func_0E8E38(int key, const char *name)
{
    unsigned int i;
    unsigned int j;

    for (i = 0; i < 4; i++) {
        if (D_00202FD8[i].key == key) {
            return 0;
        }
    }
    for (j = 0; j < 4; j++) {
        if (D_00202FD8[j].key == 0) {
            D_00202FD8[j].key = key;
            strcpy(D_00202FD8[j].name, name);
            return 1;
        }
    }
    return 0;
}
