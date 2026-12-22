/* RAC5 role
 * Symbol: func_0CCAE0
 * Name: DrawSaveSlotPage
 * Kind: descriptive
 * Subsystem: Pause menu / Save slots
 * Confidence: high
 * Behavior: Draws the save slot page of the menu. When the memory card can
 *   be used it draws the frames of four slots, the slot under the cursor in a
 *   blended color, the others in a color for used, empty or damaged slots. For
 *   a used slot it writes the level name, the play time as hours and minutes
 *   with at most 99 hours, the date decoded from binary coded decimal, the
 *   hardcore mark or the difficulty, and the save number. Empty and damaged
 *   slots get a caption. It ends with the page title and two button captions.
 * Evidence: func_139CC0 returns the state of a slot and func_139CE0 its
 *   header (memory card slot header), MEMCARD_GetHardcoreModeBit__FUi names
 *   the hardcore bit, func_138230 returns the level entry and func_138860
 *   localized text. The exact texts behind the text numbers are not read here.
 * Scope: SCUS_976.15, LEVEL_02.REL + 0x0CCAE0; 20 complete USA placements
 *   share this behavior
 */

/* LEVEL_02.REL:0x0CCAE0 */
typedef struct {
    int left;
    int top;
    int right;
    int bottom;
} Rect;

typedef struct {
    int number;
    unsigned char difficulty;
    char pad05[3];
    unsigned int ticks;
    unsigned int level;
    unsigned char day;
    unsigned char month;
    unsigned char year;
} SlotHeader;

typedef struct Blend Blend;

extern int D_00215B5C;
extern int D_00215B60;
extern Blend D_00215B98;
extern char D_00228258[];
extern char D_00228268[];
extern char D_00228280[];
extern char D_00228288[];
extern char D_00228290[];
extern char D_00228298[];

extern int sprintf(char *out, const char *format, ...);
extern char *strncat(char *out, const char *text, unsigned int length);
extern void *memset(void *destination, int value, unsigned int size);
extern int MEMCARD_GetHardcoreModeBit__FUi(unsigned int slot);
extern unsigned int func_1391B0(int unused);
extern int func_1392A8(void);
extern int func_0B4F68(unsigned int index, int enable);
extern void func_0B53B8(int list, unsigned int color, float angle);
extern unsigned int func_0B93C8(const Blend *blend);
extern void func_0AF5A0(unsigned int color);
extern void func_0B5D10(int id, int align, int x, int y, float scale_x, float scale_y, float skew_x, unsigned int color, float skew_y);
extern unsigned char func_139CC0(unsigned int slot);
extern SlotHeader *func_139CE0(unsigned int slot);
extern int func_0CCAD0(int index);
extern int func_0B5018(unsigned int id, Rect *out, float value);
extern int func_13A508(unsigned int id, Rect *rect, unsigned int color);
extern char *func_138230(unsigned int level, int special);
extern int func_0AEF90(Rect *rect);
extern int func_0AEFC0(Rect *rect);
extern void func_0B16D8(float narrow_x, float narrow_y, float wide_x, float wide_y, short x, short y, unsigned int max_width, char *text);
extern char *func_138860(int key);
extern void func_0B1A08(short x, short y, char *text, float scale_x, float scale_y);
extern void func_0B0468(short x, short y, char *text, float scale_x, float scale_y);
extern void func_0B01D0(short x, short y, char *text);
extern void func_0B17B0(short x, short y, char *text);
extern void func_0B10A0(short x, short y, char *text);

static __inline__ void DrawSprite(int id, int align)
{
    func_0B5D10(id, align, 0, 0, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
}

static __inline__ int FromBcd(unsigned char value)
{
    return (value & 0xF) + (value >> 4) * 10;
}

static __inline__ void FormatDate(char *out, const SlotHeader *header)
{
    int month = FromBcd(header->month);
    int day = FromBcd(header->day);
    int year = FromBcd(header->year);

    sprintf(out, D_00228268, func_138860(0x322), month, day, year);
}

static __inline__ int GetTitle(int mode)
{
    if (mode == 0)
        return 0x1D9;
    if (mode == 1)
        return 0x1DA;
    return 0x1D9;
}

void func_0CCAE0(void)
{
    Rect line;
    char text[0x80];
    char part[0x80];
    int visible;
    unsigned int i;
    unsigned int slot;
    int key;

    visible = func_1391B0(0) != 0;
    visible &= (unsigned char)(func_1392A8() ^ 1);
    if (visible) {
        for (i = 0; i < 4; i++) {
            int left = i * 2 + 0x4E4;
            int right = i * 2 + 0x4E5;
            int frame = i + 0x4E0;

            func_0B4F68(left, 0);
            func_0B4F68(right, 0);
            func_0B4F68(frame, 0);
        }
        func_0B53B8(0x1D, 0xFFFFFFFF, 0.0f);
        for (slot = 0; slot < 4; slot++) {
            unsigned int state;
            SlotHeader *header;
            int detail_layout;
            int name_layout;
            int time_layout;

            func_0B4F68(slot * 2 + 0x4E4, 1);
            func_0B4F68(slot * 2 + 0x4E5, 1);
            if (D_00215B5C == slot) {
                func_0AF5A0(func_0B93C8(&D_00215B98));
                DrawSprite(slot + 0x4E0, 4);
                DrawSprite(slot * 2 + 0x4E4, 4);
                DrawSprite(slot * 2 + 0x4E5, 4);
            } else {
                switch ((unsigned int)func_139CC0(slot)) {
                case 1:
                    func_0AF5A0(0xFF09A5D0);
                    break;
                case 0:
                    func_0AF5A0(0xFF09A5D0);
                    break;
                case 255:
                    func_0AF5A0(0xFF0000FF);
                    break;
                }
                DrawSprite(slot * 2 + 0x4E4, 4);
                DrawSprite(slot * 2 + 0x4E5, 4);
            }
            state = func_139CC0(slot);
            header = func_139CE0(slot);
            name_layout = slot * 4 + 0xDF;
            time_layout = slot * 4 + 0xE1;
            detail_layout = slot * 4 + 0xDE;
            switch (state) {
            case 1: {
                char *name;
                unsigned int seconds;
                unsigned int hours;
                unsigned int minutes;

                func_0B5018(func_0CCAD0(slot), &line, 0.0f);
                func_13A508(slot, &line, 0xFFFFFFFF);
                func_0B5018(name_layout, &line, 0.0f);
                name = func_138230(header->level, 1);
                func_0B16D8(0.8999999761581421f, 0.8999999761581421f, 0.75f, 0.8999999761581421f, func_0AEF90(&line), func_0AEFC0(&line), 0xB2, name);
                seconds = header->ticks / 30;
                minutes = seconds / 60 % 60;
                hours = seconds / 3600;
                hours = hours < 100 ? hours : 99;
                func_0B5018(time_layout, &line, 0.0f);
                sprintf(text, D_00228258, func_138860(0x321), hours, minutes);
                func_0B1A08(line.right, func_0AEFC0(&line), text, 0.949999988079071f, 0.949999988079071f);
                FormatDate(text, header);
                func_0B0468(line.left, func_0AEFC0(&line), text, 0.949999988079071f, 0.949999988079071f);
                func_0B5018(detail_layout, &line, 0.0f);
                memset(text, 0, sizeof(text));
                memset(part, 0, sizeof(part));
                if (MEMCARD_GetHardcoreModeBit__FUi(slot))
                    sprintf(text, D_00228280, func_138860(0x324));
                if (header->difficulty == 0) {
                    sprintf(part, D_00228288);
                    strncat(text, part, 0x40);
                } else {
                    sprintf(part, D_00228290, func_138860(0x323), header->difficulty);
                    strncat(text, part, 0x40);
                }
                func_0B01D0(line.left, func_0AEFC0(&line), text);
                sprintf(text, D_00228298, header->number, func_138860(0x325));
                func_0B17B0(line.right, func_0AEFC0(&line), text);
                break;
            }
            case 0:
                func_0B5018(name_layout, &line, 0.0f);
                func_0B10A0(func_0AEF90(&line), func_0AEFC0(&line), func_138860(0xA7C));
                break;
            case 255:
                func_0B5018(name_layout, &line, 0.0f);
                func_0B10A0(func_0AEF90(&line), func_0AEFC0(&line), func_138860(0xA7D));
                break;
            }
        }
    }
    key = GetTitle(D_00215B60);
    func_0B5018(0xEE, &line, 0.0f);
    func_0B10A0(func_0AEF90(&line), line.bottom, func_138860(key));
    if (visible) {
        func_0B5018(0xDD, &line, 0.0f);
        func_0B01D0(line.left, line.bottom, func_138860(0x223));
        func_0B5018(0xDC, &line, 0.0f);
        func_0B01D0(line.left, line.bottom, func_138860(0x1CA));
    }
}
