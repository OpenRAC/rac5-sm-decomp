/* LEVEL_03:0x1C1A48 -- per-frame check of two global request bytes: the first fires its sound once a counter reaches 26, the second fires when the linked entry is not flagged and the key lookup fails. */
typedef struct {
    char pad00[4];
    unsigned char b04;
    char pad05;
    unsigned short h06;
    char pad08[4];
    unsigned char b0C;
    unsigned char b0D;
} Req;

typedef struct {
    char pad00[0x64];
    unsigned int flags;
} Target;

typedef struct {
    Target *f0;
    unsigned int f4;
} Holder;

typedef struct {
    char pad00[0x54];
    Holder *holder;
} Obj;

extern Req D_0024BDB0;
extern int D_00221CF0[];
extern char D_00242618[];

extern void func_0B8D50(void *first, void *second);
extern void func_0273B0(int index, unsigned char value, unsigned char bit);
extern int func_082618(int *keys, int nkeys, char **out, unsigned int *idx);

void func_1C1A48(Obj *o)
{
    Holder *h = o->holder;

    if (D_0024BDB0.b0D == 1) {
        if (D_0024BDB0.b04 != 0) {
            D_0024BDB0.h06 = 0;
        }
        if (D_0024BDB0.h06 >= 0x1A) {
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 8 bytes shorter */
                func_0B8D50(D_00242618, (void *)0x2B8);
                func_0273B0(0x78, 0xFF, 1);
                D_0024BDB0.b0D = 0x40;
            } while (0);
        }
    }
    if (D_0024BDB0.b0C == 1) {
        if (h->f0 != 0 && (h->f0->flags & 1) == 0) {
            if (func_082618(D_00221CF0, 1, (char **)h, &h->f4) == 0) {
                do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 4 bytes shorter */
                    func_0B8D50(D_00242618, (void *)0x2B8);
                    func_0273B0(0x78, 0xFF, 0);
                    D_0024BDB0.b0C = 0x40;
                } while (0);
            }
        }
    }
}

/* RAC5 role
 * Symbol: func_1C1A48
 * Name: UpdateLevelSkillPoints
 * Kind: descriptive
 * Subsystem: Skill points / Level 3
 * Confidence: high
 * Behavior: Checks the two skill points of level 3 and awards each of them
 *   once. One needs 26 enemies defeated while the player has not been hurt;
 *   once he has been hurt, the count is held at 0. The other is earned when
 *   no Lvl3Bomb object is left in the level. An award shows the skill point
 *   message, sets a bit of global flag 0x78 and marks the entry with 0x40.
 * Evidence: The class table names this callback SkillPoint_L03::update.
 *   D_00242618 is mt_got_a_skill_point. PLAYER_Damage sets the byte at 0x04
 *   of D_0024BDB0, and LEVEL_03:0x0804C8 raises the count at 0x06 for an
 *   object of class kind 1 with hit result 3, a defeat. The number in
 *   D_00221CF0 is that of the class Lvl3Bomb, and func_082618 finds the
 *   next active object of it. That class kind 1 means enemies is inferred.
 * Scope: SCUS_976.15, LEVEL_03.REL + 0x1C1A48; one complete USA placement
 */
