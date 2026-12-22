/* RAC5 role
 * Symbol: func_0C79A8
 * Name: OpenItemSetScreen
 * Kind: inferred
 * Subsystem: Interface / Item set
 * Confidence: medium
 * Behavior: Prepares a screen that shows a set of seven items. It marks one
 *   stored setting, builds the set, colours its entries, and selects the entry
 *   whose item code equals the value read at setting 0x9B. It then fills one
 *   4x4 matrix from a template with a fixed 0.115 offset, sets another to
 *   identity, clears the cached node and restarts the fade from full level.
 * Evidence: func_0C7CC0 registers seven entries and func_0C7DF8 colours
 *   them; func_0B42A8 stores the selected index in the set D_00318E98;
 *   func_0C8758 is the fade state machine that uses D_001F1B48 and D_001F1B4C.
 *   The original screen name and the meaning of D_001F1B54 are unknown.
 * Scope: SCUS_976.15, LEVEL_06.REL + 0x0C79A8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_06.REL:0x0C79A8 */
typedef struct { char pad0[0xC]; unsigned char code; char pad0D[3]; } Item;
typedef struct { char pad0[0xD0]; int index; } Entry;
typedef struct Node Node;

extern Item D_00203090[];
extern char D_00318E98[];
extern float D_00206C40[];
extern float D_00319000[];
extern float D_00318FC0[];
extern Node *D_00319044[1];
extern int D_001F1B48;
extern float D_001F1B4C[1];
extern Entry *D_001F1B50;
extern int D_001F1B54;
extern float D_001F1B88[];
extern float D_00318E90;

extern void *memset(void *p, int c, unsigned int n);
extern void func_025980(int index, unsigned char value, unsigned char bit);
extern void func_0C7CC0(void);
extern void func_0C7DF8(void);
extern Entry *func_0B4D38(char *set, unsigned int index);
extern int func_0258B8(int offset, unsigned char mask);
extern int func_0B42A8(char *set, unsigned int index);
extern void func_0C7F18(void);
extern void func_0C8758(void);

void func_0C79A8(void)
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

    func_025980(0x9A, 1, 0);
    func_0C7CC0();
    func_0C7DF8();
    for (id = 0xFB2; id < 0xFB9; id++) {
        i = id - 0xFB2;
        entry = func_0B4D38(D_00318E98, i);
        item = &D_00203090[entry->index];
        code = func_0258B8(0x9B, 0xFF);
        if (item->code == code) {
            func_0B42A8(D_00318E98, i);
            D_001F1B50 = entry;
            break;
        }
    }
    node = D_00319044;
    D_001F1B54 = 0;
    m = D_00319000;
    src = D_00206C40;
    m2 = D_00318FC0;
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
    colour = D_001F1B88;
    D_00318E90 = colour[3];
    m2[0] = 1.0f;
    m2[5] = 1.0f;
    m2[10] = 1.0f;
    D_001F1B4C[0] = 1.0f;
    D_001F1B48 = 0;
    func_0C7F18();
    func_0C8758();
}
