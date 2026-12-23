/* LEVEL_02:0x1CE4A8 -- checks three flag bytes of the global status block and, for each that is armed and past its threshold (the third also needs a live cursor entry that is not yet claimed), raises the notification and marks the flag as fired. */
typedef struct Entry {
    char pad_00[0x64];
    unsigned int flags;
} Entry;

typedef struct Cursor {
    Entry *entry;
    unsigned int index;
} Cursor;

typedef struct Obj {
    char pad_00[0x54];
    Cursor *cursor;
} Obj;

extern unsigned char D_00248430[];
extern char D_0023F838[];
extern int D_0023F880[];
extern void func_0BF878(void *first, void *second);
extern void func_027CB8(int index, unsigned char value, unsigned char bit);
extern int func_0891A0(int *keys, int nkeys, char **out, unsigned int *idx);

void func_1CE4A8(Obj *o)
{
    Cursor *c = o->cursor;

    if (D_00248430[0xC] == 1 && D_00248430[8] >= 4) {
        /* The flag changes here, so this runs once. */
        func_0BF878(D_0023F838, (void *)0x2B8);
        func_027CB8(0x77, 0xFF, 4);
        D_00248430[0xC] = 0x40;

    }
    if (D_00248430[0xD] == 1 && D_00248430[9] >= 0xB) {
        do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 8 bytes shorter */
            func_0BF878(D_0023F838, (void *)0x2B8);
            func_027CB8(0x77, 0xFF, 5);
            D_00248430[0xD] = 0x40;
        } while (0);
    }
    if (D_00248430[0xE] == 1 && c->entry != 0 && (c->entry->flags & 1) == 0
        && func_0891A0(D_0023F880, 5, (char **)&c->entry, &c->index) == 0) {
        do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 4 bytes shorter */
            func_0BF878(D_0023F838, (void *)0x2B8);
            func_027CB8(0x77, 0xFF, 6);
            D_00248430[0xE] = 0x40;
        } while (0);
    }
}

/* RAC5 role
 * Symbol: func_1CE4A8
 * Name: UpdateLevelSkillPoints
 * Kind: descriptive
 * Subsystem: Skill points / Level 2
 * Confidence: high
 * Behavior: Checks the three skill points of level 2 and awards each of
 *   them once. The first needs a count of 4 and the second a count of 11 in
 *   the skill point record D_00248430. The third is earned when no object
 *   of five crate classes is left in the level. An award shows the skill
 *   point message, sets a bit of global flag 0x77 and marks the entry with
 *   0x40.
 * Evidence: The class table names this callback SkillPoint_L02::update, and
 *   the activation at LEVEL_02:0x1CE3C0 arms the entries whose bit is still
 *   clear. D_0023F838 is mt_got_a_skill_point. The update of a bury
 *   blossom, LEVEL_02:0x163180, and the Mootator code at LEVEL_02:0x1A9108
 *   raise the first count, and the callback of a floating camera,
 *   LEVEL_02:0x18AC20, the second. D_0023F880 holds the class numbers of
 *   Crate, CrateAmmo, CrateHealth and two classes whose names are not
 *   known; func_0891A0 finds the next active object of them.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x1CE4A8; one complete USA placement
 */
