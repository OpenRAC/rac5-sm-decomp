/* RAC5 role
 * Symbol: func_0AD6F0
 * Name: OpenItemSetScreen
 * Kind: inferred
 * Subsystem: Interface / Item set
 * Confidence: medium
 * Behavior: Prepares a screen that shows a set of seven items. It marks one
 *   stored setting, builds the set, colours its entries, and selects the entry
 *   whose item code equals the value read at setting 0x9B. It then fills one
 *   4x4 matrix from a template with a fixed 0.115 offset, sets another to
 *   identity, clears the cached node and restarts the fade from full level.
 * Evidence: func_0ADA08 registers seven entries and func_0ADB40 colours
 *   them; func_099FF0 stores the selected index in the set D_00243958;
 *   func_0AE4A0 is the fade state machine that uses D_001578C8 and D_001578CC.
 *   The original screen name and the meaning of D_001578D4 are unknown.
 * Scope: SCUS_976.15, LEVEL_21.REL + 0x0AD6F0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_21.REL:0x0AD6F0 */
typedef struct { char pad0[0xC]; unsigned char code; char pad0D[3]; } Item;
typedef struct { char pad0[0xD0]; int index; } Entry;
typedef struct Node Node;

extern Item D_00168990[];
extern char D_00243958[];
extern float D_0016C540[];
extern float D_00243AC0[];
extern float D_00243A80[];
extern Node *D_00243B04[1];
extern int D_001578C8;
extern float D_001578CC[1];
extern Entry *D_001578D0;
extern int D_001578D4;
extern float D_00157908[];
extern float D_00243950;

extern void *memset(void *p, int c, unsigned int n);
extern void func_0214C0(int index, unsigned char value, unsigned char bit);
extern void func_0ADA08(void);
extern void func_0ADB40(void);
extern Entry *func_09AA80(char *set, unsigned int index);
extern int func_0213F8(int offset, unsigned char mask);
extern int func_099FF0(char *set, unsigned int index);
extern void func_0ADC60(void);
extern void func_0AE4A0(void);

void func_0AD6F0(void)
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

    func_0214C0(0x9A, 1, 0);
    func_0ADA08();
    func_0ADB40();
    for (id = 0xFB2; id < 0xFB9; id++) {
        i = id - 0xFB2;
        entry = func_09AA80(D_00243958, i);
        item = &D_00168990[entry->index];
        code = func_0213F8(0x9B, 0xFF);
        if (item->code == code) {
            func_099FF0(D_00243958, i);
            D_001578D0 = entry;
            break;
        }
    }
    node = D_00243B04;
    D_001578D4 = 0;
    m = D_00243AC0;
    src = D_0016C540;
    m2 = D_00243A80;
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
    colour = D_00157908;
    D_00243950 = colour[3];
    m2[0] = 1.0f;
    m2[5] = 1.0f;
    m2[10] = 1.0f;
    D_001578CC[0] = 1.0f;
    D_001578C8 = 0;
    func_0ADC60();
    func_0AE4A0();
}
