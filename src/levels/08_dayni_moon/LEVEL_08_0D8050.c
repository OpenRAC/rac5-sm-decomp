/* RAC5 role
 * Symbol: func_0D8050
 * Name: OpenItemSetScreen
 * Kind: inferred
 * Subsystem: Interface / Item set
 * Confidence: medium
 * Behavior: Prepares a screen that shows a set of seven items. It marks one
 *   stored setting, builds the set, colours its entries, and selects the entry
 *   whose item code equals the value read at setting 0x9B. It then fills one
 *   4x4 matrix from a template with a fixed 0.115 offset, sets another to
 *   identity, clears the cached node and restarts the fade from full level.
 * Evidence: func_0D8368 registers seven entries and func_0D84A0 colours
 *   them; func_0C4898 stores the selected index in the set D_0037B398;
 *   func_0D8E00 is the fade state machine that uses D_0024BB08 and D_0024BB0C.
 *   The original screen name and the meaning of D_0024BB14 are unknown.
 * Scope: SCUS_976.15, LEVEL_08.REL + 0x0D8050; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_08.REL:0x0D8050 */
typedef struct { char pad0[0xC]; unsigned char code; char pad0D[3]; } Item;
typedef struct { char pad0[0xD0]; int index; } Entry;
typedef struct Node Node;

extern Item D_0025DE90[];
extern char D_0037B398[];
extern float D_00261A40[];
extern float D_0037B500[];
extern float D_0037B4C0[];
extern Node *D_0037B544[1];
extern int D_0024BB08;
extern float D_0024BB0C[1];
extern Entry *D_0024BB10;
extern int D_0024BB14;
extern float D_0024BB48[];
extern float D_0037B390;

extern void *memset(void *p, int c, unsigned int n);
extern void func_027AF8(int index, unsigned char value, unsigned char bit);
extern void func_0D8368(void);
extern void func_0D84A0(void);
extern Entry *func_0C5328(char *set, unsigned int index);
extern int func_027A30(int offset, unsigned char mask);
extern int func_0C4898(char *set, unsigned int index);
extern void func_0D85C0(void);
extern void func_0D8E00(void);

void func_0D8050(void)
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

    func_027AF8(0x9A, 1, 0);
    func_0D8368();
    func_0D84A0();
    for (id = 0xFB2; id < 0xFB9; id++) {
        i = id - 0xFB2;
        entry = func_0C5328(D_0037B398, i);
        item = &D_0025DE90[entry->index];
        code = func_027A30(0x9B, 0xFF);
        if (item->code == code) {
            func_0C4898(D_0037B398, i);
            D_0024BB10 = entry;
            break;
        }
    }
    node = D_0037B544;
    D_0024BB14 = 0;
    m = D_0037B500;
    src = D_00261A40;
    m2 = D_0037B4C0;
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
    colour = D_0024BB48;
    D_0037B390 = colour[3];
    m2[0] = 1.0f;
    m2[5] = 1.0f;
    m2[10] = 1.0f;
    D_0024BB0C[0] = 1.0f;
    D_0024BB08 = 0;
    func_0D85C0();
    func_0D8E00();
}
