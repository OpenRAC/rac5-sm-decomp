/* LEVEL_09:0x1A2DA8 -- steps two small state flags of a global record: state 1 waits for a handle to be reached, state 2 reports it and leaves the final value. */
typedef struct Handles {
    void *h[4];
} Handles;

typedef struct Obj {
    char pad00[0x54];
    Handles *f54;
} Obj;

typedef struct Rec {
    char pad00[4];
    unsigned char b04;
    char pad05[7];
    unsigned char b0C;
    unsigned char b0D;
} Rec;

typedef struct Cam {
    char pad00[0x59C];
    char *f59C;
} Cam;

extern Rec D_002186B0;
extern Cam D_0021C8C0;
extern char D_0020FB50[];

struct TriggerVolume;
extern int func_0810E8(const struct TriggerVolume *volume, const float *point);
extern void func_0B6218(void *first, void *second);
extern void func_0264D8(int index, unsigned char value, unsigned char bit);

void func_1A2DA8(Obj *o)
{
    Handles *h;
    Cam *cam;

    h = o->f54;
    cam = &D_0021C8C0;
    switch (D_002186B0.b0C) {
    case 0:
        break;
    case 1:
        if (func_0810E8((const struct TriggerVolume *)(h->h[0]), (const float *)(cam->f59C + 0x30)) != 0) {
            D_002186B0.b0C = 2;
            D_002186B0.b04 = 0;
        }
        break;
    case 2:
        if (D_002186B0.b04 != 0) {
            D_002186B0.b0C = 0x80;
        }
        if (func_0810E8((const struct TriggerVolume *)(h->h[1]), (const float *)(cam->f59C + 0x30)) != 0) {
            do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 4 bytes shorter */
                func_0B6218(D_0020FB50, (void *)0x2B8);
                func_0264D8(0x7B, 0xFF, 0);
            } while (0);
            D_002186B0.b0C = 0x40;
        }
        break;
    case 0x40:
        break;
    case 0x80:
        break;
    }
    switch (D_002186B0.b0D) {
    case 0:
        break;
    case 1:
        if (func_0810E8((const struct TriggerVolume *)(h->h[2]), (const float *)(cam->f59C + 0x30)) != 0) {
            D_002186B0.b0D = 2;
        }
        break;
    case 2:
        if (func_0810E8((const struct TriggerVolume *)(h->h[3]), (const float *)(cam->f59C + 0x30)) != 0) {
            func_0B6218(D_0020FB50, (void *)0x2B8);
            func_0264D8(0x7B, 0xFF, 1);
            D_002186B0.b0D = 0x40;
        }
        break;
    case 0x40:
        break;
    case 0x80:
        break;
    }
}

/* RAC5 role
 * Symbol: func_1A2DA8
 * Name: UpdateLevelSkillPoints
 * Kind: descriptive
 * Subsystem: Skill points / Level 9
 * Confidence: high
 * Behavior: Runs the two skill point tests of level 9. The first starts
 *   when the player enters the volume headStart and is won when he reaches
 *   headEnd without being hurt on the way. The second starts in the volume
 *   enemySegmentArea and is won in exitEnemySegmentArea, unless other code
 *   has marked it as failed. A win shows the skill point message, sets a
 *   bit of global flag 0x7B and marks the entry with 0x40.
 * Evidence: The class table names this callback SkillPoint_L09::update, and
 *   the four volumes have these names in the placement variables of the
 *   class. D_0020FB50 is mt_got_a_skill_point. func_0810E8 tests a point
 *   against a trigger volume; the point is the position of the player
 *   object. PLAYER_Damage sets the byte at 0x04 of D_002186B0, which turns
 *   the first entry to 0x80, failed. The weapon functions of the level
 *   write 0x80 to the second entry when the level number is 9, so that test
 *   is to cross the area without weapons.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x1A2DA8; one complete USA placement
 */
