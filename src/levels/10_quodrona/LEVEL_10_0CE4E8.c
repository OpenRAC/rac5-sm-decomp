/* RAC5 role
 * Symbol: func_0CE4E8
 * Name: OpenItemSetScreen
 * Kind: inferred
 * Subsystem: Interface / Item set
 * Confidence: medium
 * Behavior: Prepares a screen that shows a set of seven items. It marks one
 *   stored setting, builds the set, colours its entries, and selects the entry
 *   whose item code equals the value read at setting 0x9B. It then fills one
 *   4x4 matrix from a template with a fixed 0.115 offset, sets another to
 *   identity, clears the cached node and restarts the fade from full level.
 * Evidence: func_0CE800 registers seven entries and func_0CE938 colours
 *   them; func_0BACF0 stores the selected index in the set D_00335518;
 *   func_0CF298 is the fade state machine that uses D_0020BC48 and D_0020BC4C.
 *   The original screen name and the meaning of D_0020BC54 are unknown.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x0CE4E8; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_10.REL:0x0CE4E8 */
typedef struct { char pad0[0xC]; unsigned char code; char pad0D[3]; } Item;
typedef struct { char pad0[0xD0]; int index; } Entry;
typedef struct Node Node;

extern Item D_0021D190[];
extern char D_00335518[];
extern float D_00220D40[];
extern float D_00335680[];
extern float D_00335640[];
extern Node *D_003356C4[1];
extern int D_0020BC48;
extern float D_0020BC4C[1];
extern Entry *D_0020BC50;
extern int D_0020BC54;
extern float D_0020BC88[];
extern float D_00335510;

extern void *memset(void *p, int c, unsigned int n);
extern void func_026DB0(int index, unsigned char value, unsigned char bit);
extern void func_0CE800(void);
extern void func_0CE938(void);
extern Entry *func_0BB780(char *set, unsigned int index);
extern int func_026CE8(int offset, unsigned char mask);
extern int func_0BACF0(char *set, unsigned int index);
extern void func_0CEA58(void);
extern void func_0CF298(void);

void func_0CE4E8(void)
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

    func_026DB0(0x9A, 1, 0);
    func_0CE800();
    func_0CE938();
    for (id = 0xFB2; id < 0xFB9; id++) {
        i = id - 0xFB2;
        entry = func_0BB780(D_00335518, i);
        item = &D_0021D190[entry->index];
        code = func_026CE8(0x9B, 0xFF);
        if (item->code == code) {
            func_0BACF0(D_00335518, i);
            D_0020BC50 = entry;
            break;
        }
    }
    node = D_003356C4;
    D_0020BC54 = 0;
    m = D_00335680;
    src = D_00220D40;
    m2 = D_00335640;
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
    colour = D_0020BC88;
    D_00335510 = colour[3];
    m2[0] = 1.0f;
    m2[5] = 1.0f;
    m2[10] = 1.0f;
    D_0020BC4C[0] = 1.0f;
    D_0020BC48 = 0;
    func_0CEA58();
    func_0CF298();
}
