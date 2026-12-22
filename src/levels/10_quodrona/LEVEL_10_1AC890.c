/* RAC5 role
 * Symbol: func_1AC890
 * Name: ReplayPrompt::update
 * Kind: descriptive
 * Subsystem: Moby / ReplayPrompt
 * Confidence: high
 * Behavior: Does nothing until flag 0x200000 is set on the object. When
 *   saved value 0x92 is set it shows a two-choice message, and on answer 2 it
 *   clears that value, sets saved value 0xA0, and starts a sequence with three
 *   callbacks. Otherwise, unless that sequence was already started, it sets
 *   bit 8 in two record entries of the current level and shows a four-line
 *   prompt: answer 3 runs one reset path and answer 4 passes the linked entry
 *   of the object to another.
 * Evidence: The class callback table names this function as the update of
 *   ReplayPrompt. func_130310 returns message texts, func_0D8390 shows them,
 *   and func_0D7E98 returns the answer. D_00223780 is the current level number
 *   and D_00211A1C remembers that the sequence was started. What the three
 *   callbacks func_1AC820, func_1AC840 and func_1AC860 do is not described
 *   here.
 * Scope: SCUS_976.15, LEVEL_10.REL + 0x1AC890; one complete USA placement
 */

/* LEVEL_10.REL:0x1AC890 */
typedef struct {
    void *entry;
} LocalState;

typedef struct {
    char pad00[0x54];
    LocalState *data;
    char pad58[0x64 - 0x58];
    unsigned int flags;
} Moby;

extern int D_00223780;
extern unsigned char D_00211A1C;
extern void func_088150(unsigned int);
extern unsigned int func_026CE8(int, unsigned char);
extern char *func_130310(int);
extern void func_0D8390(int, char *, char *, char *);
extern void func_0BD800(unsigned int);
extern unsigned int func_0D7E98(void);
extern void func_026D60(int, unsigned char, unsigned char);
extern void func_0177E0(void);
extern void func_018C28(void);
extern void func_0BD810(void);
extern void func_0C8020(int, int, int, int, int);
extern void func_1AC820(void);
extern void func_1AC840(void);
extern void func_1AC860(void);
extern void func_026E28(int, int, int);
extern void func_0283F0(int);
extern int func_131060(void);
extern int func_019F28(int, int);
extern void func_156C38(void *);
extern void func_1961F0(void);
extern void func_018CB0(void);
extern void func_0173C8(void);

static __inline__ void SetLevelRecordBits(int s)
{
    int m = D_00223780;

    if (m == 0x16) {
        m = 3;
    } else if (m == 0x17) {
        m = 6;
    }
    m = m - 1;
    m = m * 2;
    func_026E28(m + 4, 1, (unsigned char)s);
    func_026E28(m + 0xA2, 1, (unsigned char)s);
}

void func_1AC890(Moby *moby)
{
    if ((moby->flags & 0x200000U) == 0) {
        return;
    }
    func_088150(0x200);
    if (func_026CE8(0x92, 0xFF) != 0) {
        char *text = func_130310(0x2F1);
        char *title = func_130310(0x218);

        func_0D8390(2, text, title, 0);
        func_0BD800(5);
        if (func_0D7E98() == 2) {
            func_026D60(0x92, 0, 0xFF);
            func_0177E0();
            func_018C28();
            func_026D60(0xA0, 1, 0xFF);
            func_0BD810();
            func_0C8020(0, 0, (int)func_1AC820, (int)func_1AC840, (int)func_1AC860);
            D_00211A1C = 1;
        }
    } else if (D_00211A1C == 0) {
        char *text;
        char *title;
        char *option;
        unsigned int result;

        SetLevelRecordBits(8);
        text = func_130310(0x2E8);
        title = func_130310(0x2E9);
        option = func_130310(0x2EA);
        func_0D8390(4, text, title, option);
        func_0BD800(5);
        result = func_0D7E98();
        if (result == 3) {
            func_0177E0();
            func_018C28();
            func_0283F0(0);
            func_131060();
            func_019F28(1, 1);
        } else if (result == 4) {
            func_156C38(moby->data->entry);
            func_1961F0();
            func_018CB0();
            func_0173C8();
        }
    }
}
