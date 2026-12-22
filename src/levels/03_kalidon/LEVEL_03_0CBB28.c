/* RAC5 role
 * Symbol: func_0CBB28
 * Name: InitQuickSelectPage
 * Kind: descriptive
 * Subsystem: Menu / Weapon quick select
 * Confidence: medium
 * Behavior: Prepares the quick select page of the menu. It clears the shown
 *   model and its class entry, copies the eight quick select slots from the
 *   save data into the edit list, and looks up the package and the class entry
 *   of the weapon record that func_024540 returns for category 4. It then
 *   finds the row and column of the current weapon in the 3 by 6 weapon grid,
 *   switches off the flag of every grid entry, switches on the entry of the
 *   current slot and switches off entry 0x44A.
 * Evidence: D_00219C98, D_00219C94 and D_00219D18 are the slot list, the
 *   slot cursor and the weapon grid that LEVEL_03:0x0CB138 edits, and
 *   LEVEL_03:0x0CBD08 writes the list back to 0x864 of the save data.
 *   func_0AE3D8 sets or clears the visible flag of an entry of the screen. The
 *   class entry is matched by the second word of the weapon record.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x0CBB28; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_03.REL:0x0CBB28 */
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

extern SaveData *D_0020C62C;
extern int D_00215088;
extern int D_00219C8C;
extern int D_00219C90;
extern int D_00219C94;
extern int D_00219C98[8];
extern Package *D_00219CB8;
extern ClassTable *D_00219CBC;
extern struct {
    ClassEntry *value;
} D_00219CC0;
extern unsigned char D_00219CC4;
extern int D_00219D18[3][6];

extern WeaponInfo *func_024540(unsigned int category, int id);
extern Package *func_080340(int id);
extern int func_0AE3D8(unsigned int index, int enable);

void func_0CBB28(void)
{
    WeaponInfo *info;
    unsigned int i;
    unsigned int row;
    unsigned int column;

    D_00219CB8 = 0;
    D_00219CBC = 0;
    D_00219CC0.value = 0;
    D_00219CC4 = 0;
    for (i = 0; i < 8; i++)
        D_00219C98[i] = D_0020C62C->quick_select[i];
    info = func_024540(4, -1);
    if (info != 0) {
        D_00219CB8 = func_080340(info->package);
        if (D_00219CB8 != 0) {
            D_00219CBC = D_00219CB8->classes;
            if (D_00219CBC != 0) {
                int k;

                for (k = 0; k < D_00219CBC->count; k++) {
                    if (D_00219CBC->entries[k].hash == info->hash)
                        D_00219CC0.value = &D_00219CBC->entries[k];
                }
            }
        }
    }
    D_00219C8C = -1;
    D_00219C90 = -1;
    if (D_00215088 != 0) {
        for (row = 0; row < 3; row++) {
            for (column = 0; column < 6; column++) {
                if (D_00215088 == D_00219D18[row][column]) {
                    D_00219C8C = column;
                    D_00219C90 = row;
                }
                func_0AE3D8(row * 6 + column + 0x425, 0);
            }
        }
    }
    func_0AE3D8(D_00219C94, 1);
    func_0AE3D8(0x44A, 0);
}
