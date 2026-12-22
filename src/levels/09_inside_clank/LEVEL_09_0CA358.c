/* RAC5 role
 * Symbol: func_0CA358
 * Name: OpenItemSetScreen
 * Kind: inferred
 * Subsystem: Interface / Item set
 * Confidence: medium
 * Behavior: Prepares a screen that shows a set of seven items. It marks one
 *   stored setting, builds the set, colours its entries, and selects the entry
 *   whose item code equals the value read at setting 0x9B. It then fills one
 *   4x4 matrix from a template with a fixed 0.115 offset, sets another to
 *   identity, clears the cached node and restarts the fade from full level.
 * Evidence: func_0CA670 registers seven entries and func_0CA7A8 colours
 *   them; func_0B6C58 stores the selected index in the set D_00313898;
 *   func_0CB108 is the fade state machine that uses D_001ECA48 and D_001ECA4C.
 *   The original screen name and the meaning of D_001ECA54 are unknown.
 * Scope: SCUS_976.15, LEVEL_09.REL + 0x0CA358; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_09.REL:0x0CA358 */
typedef struct { char pad0[0xC]; unsigned char code; char pad0D[3]; } Item;
typedef struct { char pad0[0xD0]; int index; } Entry;
typedef struct Node Node;

extern Item D_001FDE10[];
extern char D_00313898[];
extern float D_002019C0[];
extern float D_00313A00[];
extern float D_003139C0[];
extern Node *D_00313A44[1];
extern int D_001ECA48;
extern float D_001ECA4C[1];
extern Entry *D_001ECA50;
extern int D_001ECA54;
extern float D_001ECA88[];
extern float D_00313890;

extern void *memset(void *p, int c, unsigned int n);
extern void func_0264D8(int index, unsigned char value, unsigned char bit);
extern void func_0CA670(void);
extern void func_0CA7A8(void);
extern Entry *func_0B76E8(char *set, unsigned int index);
extern int func_026410(int offset, unsigned char mask);
extern int func_0B6C58(char *set, unsigned int index);
extern void func_0CA8C8(void);
extern void func_0CB108(void);

void func_0CA358(void)
{
    unsigned int id;
    unsigned int i;
    int code;
    Entry *entry;
    Item *item;
    float *src;
    float *m;
    float *colour;
    float *m2;
    Node **node;

    func_0264D8(0x9A, 1, 0);
    func_0CA670();
    func_0CA7A8();
    for (id = 0xFB2; id < 0xFB9; id++) {
        i = id - 0xFB2;
        entry = func_0B76E8(D_00313898, i);
        item = &D_001FDE10[entry->index];
        code = func_026410(0x9B, 0xFF);
        if (item->code == code) {
            func_0B6C58(D_00313898, i);
            D_001ECA50 = entry;
            break;
        }
    }
    node = D_00313A44;
    D_001ECA54 = 0;
    m = D_00313A00;
    src = D_002019C0;
    m2 = D_003139C0;
    m[12] = 0.115f;
    node[0] = 0;
    m[8] = src[8];
    m[9] = src[9];
    m[11] = src[11];
    m[1] = src[1];
    m[2] = src[2];
    m[3] = src[3];
    m[4] = src[4];
    m[6] = src[6];
    m[7] = src[7];
    m[15] = src[15];
    m[0] = 1.0f;
    m[5] = 1.0f;
    m[10] = 1.0f;
    m[13] = 0;
    m[14] = 0;
    memset(m2, 0, 0x40);
    colour = D_001ECA88;
    D_00313890 = colour[3];
    m2[0] = 1.0f;
    m2[5] = 1.0f;
    m2[10] = 1.0f;
    D_001ECA4C[0] = 1.0f;
    D_001ECA48 = 0;
    func_0CA8C8();
    func_0CB108();
}
