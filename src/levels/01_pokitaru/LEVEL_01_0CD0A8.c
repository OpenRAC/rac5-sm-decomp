/* RAC5 role
 * Symbol: func_0CD0A8
 * Name: OpenItemSetScreen
 * Kind: inferred
 * Subsystem: Interface / Item set
 * Confidence: medium
 * Behavior: Prepares a screen that shows a set of seven items. It marks one
 *   stored setting, builds the set, colours its entries, and selects the entry
 *   whose item code equals the value read at setting 0x9B. It then fills one
 *   4x4 matrix from a template with a fixed 0.115 offset, sets another to
 *   identity, clears the cached node and restarts the fade from full level.
 * Evidence: func_0CD3C0 registers seven entries and func_0CD4F8 colours
 *   them; func_0B99A8 stores the selected index in the set D_0032C118;
 *   func_0CDE58 is the fade state machine that uses D_00202C48 and D_00202C4C.
 *   The original screen name and the meaning of D_00202C54 are unknown.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0CD0A8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x0CD0A8 */
typedef struct { char pad0[0xC]; unsigned char code; char pad0D[3]; } Item;
typedef struct { char pad0[0xD0]; int index; } Entry;
typedef struct Node Node;

extern Item D_00214210[];
extern char D_0032C118[];
extern float D_00217DC0[];
extern float D_0032C280[];
extern float D_0032C240[];
extern Node *D_0032C2C4[1];
extern int D_00202C48;
extern float D_00202C4C[1];
extern Entry *D_00202C50;
extern int D_00202C54;
extern float D_00202C88[];
extern float D_0032C110;

extern void *memset(void *p, int c, unsigned int n);
extern void func_0274D0(int index, unsigned char value, unsigned char bit);
extern void func_0CD3C0(void);
extern void func_0CD4F8(void);
extern Entry *func_0BA438(char *set, unsigned int index);
extern int func_027408(int offset, unsigned char mask);
extern int func_0B99A8(char *set, unsigned int index);
extern void func_0CD618(void);
extern void func_0CDE58(void);

void func_0CD0A8(void)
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

    func_0274D0(0x9A, 1, 0);
    func_0CD3C0();
    func_0CD4F8();
    for (id = 0xFB2; id < 0xFB9; id++) {
        i = id - 0xFB2;
        entry = func_0BA438(D_0032C118, i);
        item = &D_00214210[entry->index];
        code = func_027408(0x9B, 0xFF);
        if (item->code == code) {
            func_0B99A8(D_0032C118, i);
            D_00202C50 = entry;
            break;
        }
    }
    node = D_0032C2C4;
    D_00202C54 = 0;
    m = D_0032C280;
    src = D_00217DC0;
    m2 = D_0032C240;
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
    colour = D_00202C88;
    D_0032C110 = colour[3];
    m2[0] = 1.0f;
    m2[5] = 1.0f;
    m2[10] = 1.0f;
    D_00202C4C[0] = 1.0f;
    D_00202C48 = 0;
    func_0CD618();
    func_0CDE58();
}
