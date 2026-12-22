/* RAC5 role
 * Symbol: func_0BB780
 * Name: OpenItemSetScreen
 * Kind: inferred
 * Subsystem: Interface / Item set
 * Confidence: medium
 * Behavior: Prepares a screen that shows a set of seven items. It marks one
 *   stored setting, builds the set, colours its entries, and selects the entry
 *   whose item code equals the value read at setting 0x9B. It then fills one
 *   4x4 matrix from a template with a fixed 0.115 offset, sets another to
 *   identity, clears the cached node and restarts the fade from full level.
 * Evidence: func_0BBA98 registers seven entries and func_0BBBD0 colours
 *   them; func_0A79D0 stores the selected index in the set D_0027A518;
 *   func_0BC530 is the fade state machine that uses D_001B1F78 and D_001B1F7C.
 *   The original screen name and the meaning of D_001B1F84 are unknown.
 * Scope: SCUS_976.15, LEVEL_18.REL + 0x0BB780; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_18.REL:0x0BB780 */
typedef struct { char pad0[0xC]; unsigned char code; char pad0D[3]; } Item;
typedef struct { char pad0[0xD0]; int index; } Entry;
typedef struct Node Node;

extern Item D_001CA650[];
extern char D_0027A518[];
extern float D_001CE200[];
extern float D_0027A680[];
extern float D_0027A640[];
extern Node *D_0027A6C4[1];
extern int D_001B1F78;
extern float D_001B1F7C[1];
extern Entry *D_001B1F80;
extern int D_001B1F84;
extern float D_001B1FB8[];
extern float D_0027A510;

extern void *memset(void *p, int c, unsigned int n);
extern void func_024520(int index, unsigned char value, unsigned char bit);
extern void func_0BBA98(void);
extern void func_0BBBD0(void);
extern Entry *func_0A8460(char *set, unsigned int index);
extern int func_024458(int offset, unsigned char mask);
extern int func_0A79D0(char *set, unsigned int index);
extern void func_0BBCF0(void);
extern void func_0BC530(void);

void func_0BB780(void)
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

    func_024520(0x9A, 1, 0);
    func_0BBA98();
    func_0BBBD0();
    for (id = 0xFB2; id < 0xFB9; id++) {
        i = id - 0xFB2;
        entry = func_0A8460(D_0027A518, i);
        item = &D_001CA650[entry->index];
        code = func_024458(0x9B, 0xFF);
        if (item->code == code) {
            func_0A79D0(D_0027A518, i);
            D_001B1F80 = entry;
            break;
        }
    }
    node = D_0027A6C4;
    D_001B1F84 = 0;
    m = D_0027A680;
    src = D_001CE200;
    m2 = D_0027A640;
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
    colour = D_001B1FB8;
    D_0027A510 = colour[3];
    m2[0] = 1.0f;
    m2[5] = 1.0f;
    m2[10] = 1.0f;
    D_001B1F7C[0] = 1.0f;
    D_001B1F78 = 0;
    func_0BBCF0();
    func_0BC530();
}
