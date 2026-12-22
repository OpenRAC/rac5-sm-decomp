/* RAC5 role
 * Symbol: func_0CF108
 * Name: OpenItemSetScreen
 * Kind: inferred
 * Subsystem: Interface / Item set
 * Confidence: medium
 * Behavior: Prepares a screen that shows a set of seven items. It marks one
 *   stored setting, builds the set, colours its entries, and selects the entry
 *   whose item code equals the value read at setting 0x9B. It then fills one
 *   4x4 matrix from a template with a fixed 0.115 offset, sets another to
 *   identity, clears the cached node and restarts the fade from full level.
 * Evidence: func_0CF420 registers seven entries and func_0CF558 colours
 *   them; func_0BBA08 stores the selected index in the set D_00341A18;
 *   func_0CFEB8 is the fade state machine that uses D_00216F48 and D_00216F4C.
 *   The original screen name and the meaning of D_00216F54 are unknown.
 * Scope: SCUS_976.15, LEVEL_07.REL + 0x0CF108; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_07.REL:0x0CF108 */
typedef struct { char pad0[0xC]; unsigned char code; char pad0D[3]; } Item;
typedef struct { char pad0[0xD0]; int index; } Entry;
typedef struct Node Node;

extern Item D_00228F10[];
extern char D_00341A18[];
extern float D_0022CAC0[];
extern float D_00341B80[];
extern float D_00341B40[];
extern Node *D_00341BC4[1];
extern int D_00216F48;
extern float D_00216F4C[1];
extern Entry *D_00216F50;
extern int D_00216F54;
extern float D_00216F88[];
extern float D_00341A10;

extern void *memset(void *p, int c, unsigned int n);
extern void func_027830(int index, unsigned char value, unsigned char bit);
extern void func_0CF420(void);
extern void func_0CF558(void);
extern Entry *func_0BC498(char *set, unsigned int index);
extern int func_027768(int offset, unsigned char mask);
extern int func_0BBA08(char *set, unsigned int index);
extern void func_0CF678(void);
extern void func_0CFEB8(void);

void func_0CF108(void)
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

    func_027830(0x9A, 1, 0);
    func_0CF420();
    func_0CF558();
    for (id = 0xFB2; id < 0xFB9; id++) {
        i = id - 0xFB2;
        entry = func_0BC498(D_00341A18, i);
        item = &D_00228F10[entry->index];
        code = func_027768(0x9B, 0xFF);
        if (item->code == code) {
            func_0BBA08(D_00341A18, i);
            D_00216F50 = entry;
            break;
        }
    }
    node = D_00341BC4;
    D_00216F54 = 0;
    m = D_00341B80;
    src = D_0022CAC0;
    m2 = D_00341B40;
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
    colour = D_00216F88;
    D_00341A10 = colour[3];
    m2[0] = 1.0f;
    m2[5] = 1.0f;
    m2[10] = 1.0f;
    D_00216F4C[0] = 1.0f;
    D_00216F48 = 0;
    func_0CF678();
    func_0CFEB8();
}
