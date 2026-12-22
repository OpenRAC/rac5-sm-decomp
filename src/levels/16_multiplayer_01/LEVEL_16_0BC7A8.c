/* RAC5 role
 * Symbol: func_0BC7A8
 * Name: OpenItemSetScreen
 * Kind: inferred
 * Subsystem: Interface / Item set
 * Confidence: medium
 * Behavior: Prepares a screen that shows a set of seven items. It marks one
 *   stored setting, builds the set, colours its entries, and selects the entry
 *   whose item code equals the value read at setting 0x9B. It then fills one
 *   4x4 matrix from a template with a fixed 0.115 offset, sets another to
 *   identity, clears the cached node and restarts the fade from full level.
 * Evidence: func_0BCAC0 registers seven entries and func_0BCBF8 colours
 *   them; func_0A89F8 stores the selected index in the set D_0027A198;
 *   func_0BD558 is the fade state machine that uses D_001B0AF8 and D_001B0AFC.
 *   The original screen name and the meaning of D_001B0B04 are unknown.
 * Scope: SCUS_976.15, LEVEL_16.REL + 0x0BC7A8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_16.REL:0x0BC7A8 */
typedef struct { char pad0[0xC]; unsigned char code; char pad0D[3]; } Item;
typedef struct { char pad0[0xD0]; int index; } Entry;
typedef struct Node Node;

extern Item D_001C90D0[];
extern char D_0027A198[];
extern float D_001CCC80[];
extern float D_0027A300[];
extern float D_0027A2C0[];
extern Node *D_0027A344[1];
extern int D_001B0AF8;
extern float D_001B0AFC[1];
extern Entry *D_001B0B00;
extern int D_001B0B04;
extern float D_001B0B38[];
extern float D_0027A190;

extern void *memset(void *p, int c, unsigned int n);
extern void func_024F70(int index, unsigned char value, unsigned char bit);
extern void func_0BCAC0(void);
extern void func_0BCBF8(void);
extern Entry *func_0A9488(char *set, unsigned int index);
extern int func_024EA8(int offset, unsigned char mask);
extern int func_0A89F8(char *set, unsigned int index);
extern void func_0BCD18(void);
extern void func_0BD558(void);

void func_0BC7A8(void)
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

    func_024F70(0x9A, 1, 0);
    func_0BCAC0();
    func_0BCBF8();
    for (id = 0xFB2; id < 0xFB9; id++) {
        i = id - 0xFB2;
        entry = func_0A9488(D_0027A198, i);
        item = &D_001C90D0[entry->index];
        code = func_024EA8(0x9B, 0xFF);
        if (item->code == code) {
            func_0A89F8(D_0027A198, i);
            D_001B0B00 = entry;
            break;
        }
    }
    node = D_0027A344;
    D_001B0B04 = 0;
    m = D_0027A300;
    src = D_001CCC80;
    m2 = D_0027A2C0;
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
    colour = D_001B0B38;
    D_0027A190 = colour[3];
    m2[0] = 1.0f;
    m2[5] = 1.0f;
    m2[10] = 1.0f;
    D_001B0AFC[0] = 1.0f;
    D_001B0AF8 = 0;
    func_0BCD18();
    func_0BD558();
}
