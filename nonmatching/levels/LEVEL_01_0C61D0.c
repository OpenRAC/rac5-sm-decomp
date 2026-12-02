/* USA LEVEL_01.REL:0x0C61D0. Retained C hypothesis.
 * GNU EE (pinned, gnu-ee-trial) links 1796 bytes against 1924.
 * First differing word at +0x4 in the linked body.
 * Reopen with the two 128-byte buffers and slot-specific branches assigned
 * their original stack lifetimes. The first shifted named call is the time-
 * line sprintf.
 */
typedef struct {
    int left, top, right, bottom;
} MenuRect;

typedef struct {
    int number;
    unsigned char difficulty;
    char pad05[3];
    unsigned int ticks;
    unsigned int area;
    unsigned char date[3];
} SaveInfo;

extern unsigned int D_00200B9C;
extern int D_00200BA0;
extern char D_00200BD8[];
extern char D_002132D8[], D_002132E8[], D_00213300[], D_00213308[];
extern char D_00213310[], D_00213318[];

extern unsigned int func_132E00(void);
extern int func_132EF8(void);
extern int func_0AE658(unsigned int, int);
extern void func_0AEAA8(int, unsigned int, float);
extern int func_0B2AB8(char *);
extern void func_0A8C90(unsigned int);
extern void func_0AF400(int, int, int, int, unsigned int, float, float, float, float);
extern int func_133910(unsigned int);
extern SaveInfo *func_133930(unsigned int);
extern unsigned int func_0C61C0(unsigned int);
extern int func_0AE708(int, void *, float);
extern void func_134158(unsigned int, void *, unsigned int);
extern char *func_131E80(unsigned int, int);
extern int func_0A8680(void *);
extern int func_0A86B0(char *);
extern void func_0AADC8(float, float, float, float, short, short, unsigned int, unsigned char *);
extern char *func_1324B0(int);
extern int sprintf(char *, const char *, ...);
extern void *memset(void *, int, unsigned int);
extern char *strncat(char *, const char *, unsigned int);
extern int MEMCARD_GetHardcoreModeBit__FUi(unsigned int);
extern void func_0AB0F8(int, int, char *, float, float);
extern void func_0A9B58(int, int, char *, float, float);
extern void func_0A98C0(int, int, char *);
extern void func_0AAEA0(int, int, char *);
extern void func_0AA790(int, int, char *);

void func_0C61D0(void)
{
    MenuRect rect;
    SaveInfo *info;
    char line[128], detail[128];
    char *text;
    unsigned int show_slots, slot, seconds, hours, minutes;
    int slot_state, left_icon, right_icon, label;
    int day, month, year;
    short x, y;

    show_slots = func_132E00() != 0;
    show_slots &= func_132EF8() ^ 1;
    if (show_slots) {
        for (slot = 0; slot < 4; ++slot) {
            func_0AE658(0x4e4 + 2 * slot, 0);
            func_0AE658(0x4e5 + 2 * slot, 0);
            func_0AE658(0x4e0 + slot, 0);
        }

        func_0AEAA8(0x1d, 0xffffffff, 0.0f);
        for (slot = 0; slot < 4; ++slot) {
            left_icon = 0x4e4 + 2 * slot;
            right_icon = 0x4e5 + 2 * slot;
            func_0AE658(left_icon, 1);
            func_0AE658(right_icon, 1);

            if (D_00200B9C == slot) {
                func_0A8C90(func_0B2AB8(D_00200BD8));
                func_0AF400(0x4e0 + slot, 4, 0, 0, 0xffffffff, 1.0f, 1.0f, 0.0f, 0.0f);
                func_0AF400(left_icon, 4, 0, 0, 0xffffffff, 1.0f, 1.0f, 0.0f, 0.0f);
                func_0AF400(right_icon, 4, 0, 0, 0xffffffff, 1.0f, 1.0f, 0.0f, 0.0f);
            } else {
                slot_state = func_133910(slot);
                if (slot_state == 1 || slot_state == 0)
                    func_0A8C90(0xff09a5d0);
                else if (slot_state == 255)
                    func_0A8C90(0xff0000ff);
                func_0AF400(left_icon, 4, 0, 0, 0xffffffff, 1.0f, 1.0f, 0.0f, 0.0f);
                func_0AF400(right_icon, 4, 0, 0, 0xffffffff, 1.0f, 1.0f, 0.0f, 0.0f);
            }

            slot_state = func_133910(slot);
            info = func_133930(slot);
            label = 0xdf + 4 * slot;
            if (slot_state == 1) {
                func_0AE708(func_0C61C0(slot), &rect, 0.0f);
                func_134158(slot, &rect, 0xffffffff);
                func_0AE708(label, &rect, 0.0f);
                text = func_131E80(info->area, 1);
                x = func_0A8680(&rect);
                y = func_0A86B0((char *)&rect);
                func_0AADC8(0.9f, 0.9f, 0.75f, 0.9f, x, y, 0xb2, (unsigned char *)text);

                seconds = info->ticks / 30;
                hours = seconds / 3600;
                minutes = (seconds / 60) % 60;
                if (hours > 99)
                    hours = 99;
                func_0AE708(label + 2, &rect, 0.0f);
                text = func_1324B0(0x321);
                sprintf(line, D_002132D8, text, (int)hours, (int)minutes);
                x = rect.right;
                y = func_0A86B0((char *)&rect);
                func_0AB0F8(x, y, line, 0.95f, 0.95f);

                day = (info->date[1] & 15) + (info->date[1] >> 4) * 10;
                month = (info->date[0] & 15) + (info->date[0] >> 4) * 10;
                year = (info->date[2] & 15) + (info->date[2] >> 4) * 10;
                text = func_1324B0(0x322);
                sprintf(line, D_002132E8, text, day, month, year);
                x = rect.left;
                y = func_0A86B0((char *)&rect);
                func_0A9B58(x, y, line, 0.95f, 0.95f);

                func_0AE708(label - 1, &rect, 0.0f);
                memset(line, 0, sizeof(line));
                memset(detail, 0, sizeof(detail));
                if (MEMCARD_GetHardcoreModeBit__FUi(slot)) {
                    text = func_1324B0(0x324);
                    sprintf(line, D_00213300, text);
                }
                if (!info->difficulty) {
                    sprintf(detail, D_00213308);
                    strncat(line, detail, 0x40);
                } else {
                    text = func_1324B0(0x323);
                    sprintf(detail, D_00213310, text, info->difficulty);
                    strncat(line, detail, 0x40);
                }

                x = rect.left;
                y = func_0A86B0((char *)&rect);
                func_0A98C0(x, y, line);
                text = func_1324B0(0x325);
                sprintf(line, D_00213318, info->number, text);
                x = rect.right;
                y = func_0A86B0((char *)&rect);
                func_0AAEA0(x, y, line);
            } else if (slot_state == 0 || slot_state == 255) {
                func_0AE708(label, &rect, 0.0f);
                x = func_0A8680(&rect);
                y = func_0A86B0((char *)&rect);
                text = func_1324B0(slot_state == 0 ? 0xa7c : 0xa7d);
                func_0AA790(x, y, text);
            }
        }
    }

    label = D_00200BA0 == 1 ? 0x1da : 0x1d9;
    func_0AE708(0xee, &rect, 0.0f);
    x = func_0A8680(&rect);
    y = rect.bottom;
    text = func_1324B0(label);
    func_0AA790(x, y, text);
    if (show_slots) {
        func_0AE708(0xdd, &rect, 0.0f);
        x = rect.left;
        y = rect.bottom;
        text = func_1324B0(0x223);
        func_0A98C0(x, y, text);
        func_0AE708(0xdc, &rect, 0.0f);
        text = func_1324B0(0x1ca);
        func_0A98C0((short)rect.left, (short)rect.bottom, text);
    }
}
