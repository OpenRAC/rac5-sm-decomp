/* RAC5 role
 * Symbol: func_0BC080
 * Name: OpenItemSetScreen
 * Kind: inferred
 * Subsystem: Interface / Item set
 * Confidence: medium
 * Behavior: Prepares a screen that shows a set of seven items. It marks one
 *   stored setting, builds the set, colours its entries, and selects the entry
 *   whose item code equals the value read at setting 0x9B. It then fills one
 *   4x4 matrix from a template with a fixed 0.115 offset, sets another to
 *   identity, clears the cached node and restarts the fade from full level.
 * Evidence: func_0BC398 registers seven entries and func_0BC4D0 colours
 *   them; func_0A82D0 stores the selected index in the set D_0027A318;
 *   func_0BCE30 is the fade state machine that uses D_001B1C78 and D_001B1C7C.
 *   The original screen name and the meaning of D_001B1C84 are unknown.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x0BC080; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x0BC080 */
typedef struct { char pad0[0xC]; unsigned char code; char pad0D[3]; } Item;
typedef struct { char pad0[0xD0]; int index; } Entry;
typedef struct Node Node;

extern Item D_001CA2D0[];
extern char D_0027A318[];
extern float D_001CDE80[];
extern float D_0027A480[];
extern float D_0027A440[];
extern Node *D_0027A4C4[1];
extern int D_001B1C78;
extern float D_001B1C7C[1];
extern Entry *D_001B1C80;
extern int D_001B1C84;
extern float D_001B1CB8[];
extern float D_0027A310;

extern void *memset(void *p, int c, unsigned int n);
extern void func_024B18(int index, unsigned char value, unsigned char bit);
extern void func_0BC398(void);
extern void func_0BC4D0(void);
extern Entry *func_0A8D60(char *set, unsigned int index);
extern int func_024A50(int offset, unsigned char mask);
extern int func_0A82D0(char *set, unsigned int index);
extern void func_0BC5F0(void);
extern void func_0BCE30(void);

void func_0BC080(void)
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

    func_024B18(0x9A, 1, 0);
    func_0BC398();
    func_0BC4D0();
    for (id = 0xFB2; id < 0xFB9; id++) {
        i = id - 0xFB2;
        entry = func_0A8D60(D_0027A318, i);
        item = &D_001CA2D0[entry->index];
        code = func_024A50(0x9B, 0xFF);
        if (item->code == code) {
            func_0A82D0(D_0027A318, i);
            D_001B1C80 = entry;
            break;
        }
    }
    node = D_0027A4C4;
    D_001B1C84 = 0;
    m = D_0027A480;
    src = D_001CDE80;
    m2 = D_0027A440;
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
    colour = D_001B1CB8;
    D_0027A310 = colour[3];
    m2[0] = 1.0f;
    m2[5] = 1.0f;
    m2[10] = 1.0f;
    D_001B1C7C[0] = 1.0f;
    D_001B1C78 = 0;
    func_0BC5F0();
    func_0BCE30();
}
