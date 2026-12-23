/* RAC5 role
 * Symbol: func_14E490
 * Name: ReactToOwnerFlags
 * Kind: inferred
 * Subsystem: Pickup / Voice feedback
 * Confidence: medium
 * Behavior: Does nothing when the flag word of the record is zero. With flag
 *   1 and matching owners it requests a voice line through func_0AD270. With
 *   flag 2, matching owners and an accepted owner state it runs func_034EA8 on
 *   the owner, requests a second voice line unless the game mode is 2, and
 *   stores a slot value chosen from D_001D8428 by the ratio of elapsed time,
 *   together with that ratio.
 * Evidence: func_0641D0 checks a state field of the owner, func_0AD270 takes
 *   a slot, a voice name and an id, and func_0AF440 writes a flag, a value and
 *   a float into three tables. The names of the two flags and the unit of the
 *   times at offsets 8 and 0xC are not established.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x14E490; 12 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x14E490 */
typedef struct Rec {
    char *owner;
    char pad04[4];
    float start;
    float end;
    char pad10[0x2C];
    unsigned int flags;
} Rec;

typedef struct Obj {
    char pad00[0x58];
    Rec *rec;
} Obj;

typedef struct Msg {
    char *owner;
} Msg;

typedef struct Game {
    char pad00[0x24];
    int mode;
} Game;

typedef struct Entry {
    int value;
    int pad04[3];
} Entry;

extern char D_001EF100[];
extern char D_001EF118[];
extern Entry D_001D8428[];
extern Game *D_001C4C2C;

extern int func_0AD270(int slot, char *voice, int id, unsigned int frames);
extern int func_0641D0(char *object);
extern void func_034EA8(void *obj);
extern void func_0AF440(int idx, int value, unsigned char flag, float f);

void func_14E490(Obj *o, Msg *other)
{
    Rec *rec = o->rec;
    float ratio;

    if (rec->flags == 0)
        return;
    if (rec->flags & 1) {
        if (rec->owner == other->owner)
            func_0AD270(0, D_001EF100, -0x89, 0xFFFFFFFF);
    }
    do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 8 bytes shorter */
        if (rec->flags & 2) {
            if (rec->owner == other->owner && func_0641D0(rec->owner) != 0) {
                func_034EA8(other->owner);
                do { /* FAKEMATCH: the do { } while (0) group only steers the compiler; without it the code is 4 bytes shorter */
                    if ((D_001C4C2C->mode ^ 2) != 0)
                        func_0AD270(0, D_001EF118, -0x8A, 0xFFFFFFFF);
                } while (0);
                ratio = (rec->end - rec->start) / (rec->end - 0.1f);
                func_0AF440(0, D_001D8428[(int)(ratio * 3.0f)].value, 3, ratio);
            }
        }
    } while (0);
}
