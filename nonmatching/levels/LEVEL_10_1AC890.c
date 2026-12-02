/* Provisional C reconstruction.
 * LEVEL_10.REL 0x1AC890 548/548 bytes, first differing word +0x50, 53 differing words.
 * Profile pinned, assembler gnu-ee-trial, -quiet -O2 -G0.
 * Resolve metadata and the early-return branch layout at the first difference.
 */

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
extern void func_026E28(int, unsigned short, unsigned char);
extern void func_0283F0(int);
extern int func_131060(void);
extern int func_019F28(int, int);
extern void func_156C38(void *);
extern void func_1961F0(void);
extern void func_018CB0(void);
extern void func_0173C8(void);

void func_1AC890(Moby *moby)
{
    char *text, *title, *option;
    unsigned int result;
    unsigned char bit;
    int level;

    if ((moby->flags & 0x200000U) == 0) {
        return;
    }
    func_088150(0x200);
    if (func_026CE8(0x92, 0xFF) != 0) {
        text = func_130310(0x2F1);
        title = func_130310(0x218);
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
        level = D_00223780;
        if (level == 0x16) {
            level = 3;
        } else if (level == 0x17) {
            level = 6;
        }
        bit = 8;
        level = (level - 1) * 2;
        func_026E28(level + 4, 1, bit);
        func_026E28(level + 0xA2, 1, bit);
        text = func_130310(0x2E8);
        title = func_130310(0x2E9);
        option = func_130310(0x2EA);
        func_0D8390(4, text, title, option);
        func_0BD800(5);
        result = func_0D7E98();
        switch (result) {
        case 3:
            func_0177E0();
            func_018C28();
            func_0283F0(0);
            func_131060();
            func_019F28(1, 1);
            break;
        case 4:
            func_156C38(moby->data->entry);
            func_1961F0();
            func_018CB0();
            func_0173C8();
            break;
        }
    }
}
