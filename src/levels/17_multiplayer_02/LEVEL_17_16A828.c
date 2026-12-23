extern void func_06FF78(void *o, int n);
extern void func_0A7488(int i, void *prev, int id);
extern char D_001C9608[];
extern char D_001C9620[];

void func_16A828(unsigned char *obj)
{
    struct S { void *e[6]; } *p;
    unsigned char *s1;
    unsigned int i;
    int found;
    int k;

    s1 = *(unsigned char **)(obj + 0x58);
    if (obj[0x45] == 0) {
        if (s1[0x1C] == 0)
            return;
        if (s1[0x1D] == 0)
            return;
        p = *(struct S **)(obj + 0x54);
        found = 0;
        for (i = 0; i < 5; i++) {
            if (p->e[i] != 0 && (*(int *)((char *)p->e[i] + 0x64) & 1)) {
                found = 1;
                break;
            }
        }
        if (found)
            return;
        func_06FF78(p->e[5], 1);
        s1[0x1D] = 0;
        k = 0;
        do {
            if (*(int *)s1 != 0) {
                do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 6 of 71 words differ */ func_0A7488(k, D_001C9608, 0x68B); } while (0);
            } else {
                do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it 4 of 71 words differ */ func_0A7488(k, D_001C9620, 0x68A); } while (0);
            }
            k++;
        } while (k < 2);
    } else if (obj[0x45] == 1) {
        func_06FF78(obj, 1);
    }
}

/* RAC5 role
 * Symbol: func_16A828
 * Name: UpdateSpawnBuilding
 * Kind: descriptive
 * Subsystem: Objects / SpawnBuilding
 * Confidence: high
 * Behavior: Per-frame step of a spawn building. A standing building with a
 *   force field looks at its five generators; when none of them is active
 *   any more it shuts the force field down, only once, and both players
 *   hear and read the force field message of the blue or the red team. A
 *   building in state 1 shuts itself down.
 * Evidence: SpawnBuilding::update only calls this function. The placement
 *   variables of the class are generator[5] and forcefield, and func_06FF78
 *   ends an object. The strings are mp39_blue_forcefield and
 *   mp38_red_forcefield. The activation at LEVEL_17:0x16A318 sets the team
 *   and the kind of building, and LEVEL_17:0x16A650 sets state 1 when the
 *   health is used up.
 * Scope: SCUS_976.15, LEVEL_17.REL + 0x16A828; one complete USA placement
 */
