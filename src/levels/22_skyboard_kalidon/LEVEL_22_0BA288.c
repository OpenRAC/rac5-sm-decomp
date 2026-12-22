/* RAC5 role
 * Symbol: func_0BA288
 * Name: InitQuickSelectPage
 * Kind: descriptive
 * Subsystem: Menu / Weapon quick select
 * Confidence: medium
 * Behavior: Prepares the quick select page of the menu. It clears the shown
 *   model and its class entry, copies the eight quick select slots from the
 *   save data into the edit list, and looks up the package and the class entry
 *   of the weapon record that func_01F4A8 returns for category 4. It then
 *   finds the row and column of the current weapon in the 3 by 6 weapon grid,
 *   switches off the flag of every grid entry, switches on the entry of the
 *   current slot and switches off entry 0x44A.
 * Evidence: D_00160998, D_00160994 and D_00160A18 are the slot list, the
 *   slot cursor and the weapon grid that LEVEL_03:0x0CB138 edits, and
 *   LEVEL_03:0x0CBD08 writes the list back to 0x864 of the save data.
 *   func_09CC68 sets or clears the visible flag of an entry of the screen. The
 *   class entry is matched by the second word of the weapon record.
 * Scope: SCUS_976.15, LEVEL_22.REL + 0x0BA288; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_22.REL:0x0BA288 */
typedef struct {
    char pad_00[0x20];
    int hash;
    char pad_24[0x10];
} ClassEntry;

typedef struct {
    char pad_00[4];
    ClassEntry *entries;
    char pad_08[0x34];
    unsigned char count;
} ClassTable;

typedef struct {
    char pad_00[0x40];
    ClassTable *classes;
} Package;

typedef struct {
    int package;
    int hash;
} WeaponInfo;

typedef struct {
    char pad_000[0x864];
    int quick_select[8];
} SaveData;

extern SaveData *D_0015332C;
extern int D_0015BD88;
extern int D_0016098C;
extern int D_00160990;
extern int D_00160994;
extern int D_00160998[8];
extern Package *D_001609B8;
extern ClassTable *D_001609BC;
extern struct {
    ClassEntry *value;
} D_001609C0;
extern unsigned char D_001609C4;
extern int D_00160A18[3][6];

extern WeaponInfo *func_01F4A8(unsigned int category, int id);
extern Package *func_072F38(int id);
extern int func_09CC68(unsigned int index, int enable);

void func_0BA288(void)
{
    WeaponInfo *info;
    unsigned int i;
    unsigned int row;
    unsigned int column;

    D_001609B8 = 0;
    D_001609BC = 0;
    D_001609C0.value = 0;
    D_001609C4 = 0;
    for (i = 0; i < 8; i++)
        D_00160998[i] = D_0015332C->quick_select[i];
    info = func_01F4A8(4, -1);
    if (info != 0) {
        D_001609B8 = func_072F38(info->package);
        if (D_001609B8 != 0) {
            D_001609BC = D_001609B8->classes;
            if (D_001609BC != 0) {
                int k;

                for (k = 0; k < D_001609BC->count; k++) {
                    if (D_001609BC->entries[k].hash == info->hash)
                        D_001609C0.value = &D_001609BC->entries[k];
                }
            }
        }
    }
    D_0016098C = -1;
    D_00160990 = -1;
    if (D_0015BD88 != 0) {
        for (row = 0; row < 3; row++) {
            for (column = 0; column < 6; column++) {
                if (D_0015BD88 == D_00160A18[row][column]) {
                    D_0016098C = column;
                    D_00160990 = row;
                }
                func_09CC68(row * 6 + column + 0x425, 0);
            }
        }
    }
    func_09CC68(D_00160994, 1);
    func_09CC68(0x44A, 0);
}
