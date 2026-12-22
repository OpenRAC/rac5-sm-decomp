/* RAC5 role
 * Symbol: func_016200
 * Name: DrawSaveSlots
 * Kind: descriptive
 * Subsystem: Frontend / Memory card
 * Confidence: high
 * Behavior: Draws the save slot screen. When the card is ready and not busy
 *   it hides and redraws the frames of the four slots, tinting the selected
 *   one, and for each used slot prints the picture, the level name, the play
 *   time as hours and minutes, the date, the hardcore mark with the challenge
 *   level and the bolt count; empty and damaged slots get a message. It then
 *   prints the title of the current mode and, when slots are shown, two button
 *   hints.
 * Evidence: func_0212D0 returns the slot header of the memory card module
 *   and MEMCARD_GetHardcoreModeBit names the hardcore flag; texts come from
 *   func_01F778 by number and are placed with the rectangles of func_010018.
 *   The play time is the frame count divided by 30.
 * Scope: SCUS_976.15, FRONTEND.REL + 0x016200; one complete USA placement
 */

/* FRONTEND.REL:0x016200 */
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct {
    int x0;
    int y0;
    int x1;
    int y1;
} Rect;

typedef struct {
    u32 bolts;
    u8 challenge;
    char pad05[3];
    u32 frames;
    int level;
    u8 day;
    u8 month;
    u8 year;
    char pad13;
} SlotHeader;

extern u32 D_00030424;
extern u32 D_00030428;
extern char D_00030458[];
extern const char D_00108088[];
extern const char D_00108098[];
extern const char D_001080B0[];
extern const char D_001080B8[];
extern const char D_001080C0[];
extern const char D_001080C8[];

extern int func_0207D0(int a);
extern int func_0208C8(void);
extern int func_00FF68(u32 index, int enable);
extern void func_010348(int list, u32 color, float angle);
extern u32 func_011FD8(void *fade);
extern void func_00B8E0(u32 color);
extern void func_010CA0(int id, u8 layer, int x, int y, float scale_x, float scale_y, float depth, u32 color, float angle);
extern u8 func_0212B0(u32 slot);
extern SlotHeader *func_0212D0(u32 slot);
extern int func_0161F0(int index);
extern int func_010018(u32 id, Rect *rect, float angle);
extern int func_021A30(u32 id, Rect *rect, u32 color);
extern char *func_01FDD0(int level, int kind);
extern int func_00B5E0(Rect *rect);
extern int func_00B610(Rect *rect);
extern void func_00D618(float narrow_x, float narrow_y, float wide_x, float wide_y, short x, short y, u32 max_width, char *text);
extern char *func_01F778(int id);
extern void func_00D948(short x, short y, char *text, float scale_x, float scale_y);
extern void func_00C7A8(short x, short y, char *text, float scale_x, float scale_y);
extern void func_00C510(short x, short y, char *text);
extern void func_00D6F0(short x, short y, char *text);
extern void func_00CFE0(short x, short y, char *text);
extern int MEMCARD_GetHardcoreModeBit__FUi(u32 slot);
extern int sprintf(char *out, const char *format, ...);
extern char *strncat(char *out, const char *in, u32 size);
extern void *memset(void *out, int value, u32 size);

static inline void DrawSprite(int id)
{
    func_010CA0(id, 4, 0, 0, 1.0f, 1.0f, 0.0f, 0xFFFFFFFF, 0.0f);
}

static inline int FromBcd(u8 value)
{
    return (value & 0xF) + (value >> 4) * 10;
}

void func_016200(void)
{
    Rect rect;
    char line[128];
    char part[128];
    int active;
    u32 i;
    int title;

    active = func_0207D0(0) != 0;
    active &= (u8)(func_0208C8() ^ 1);
    if (active) {
        u32 n;

        for (n = 0; n < 4; n++) {
            int left = n * 2 + 0x4E4;
            int right = n * 2 + 0x4E5;
            int frame = n + 0x4E0;

            func_00FF68(left, 0);
            func_00FF68(right, 0);
            func_00FF68(frame, 0);
        }
        func_010348(0x1D, 0xFFFFFFFF, 0.0f);
        for (i = 0; i < 4; i++) {
            u32 status;
            SlotHeader *header;
            int challenge_id;
            int name_id;
            int time_id;

            func_00FF68(i * 2 + 0x4E4, 1);
            func_00FF68(i * 2 + 0x4E5, 1);
            if (D_00030424 == i) {
                func_00B8E0(func_011FD8(D_00030458));
                DrawSprite(i + 0x4E0);
                DrawSprite(i * 2 + 0x4E4);
                DrawSprite(i * 2 + 0x4E5);
            } else {
                switch ((u32)func_0212B0(i)) {
                case 0:
                    func_00B8E0(0xFF09A5D0);
                    break;
                case 1:
                    func_00B8E0(0xFF09A5D0);
                    break;
                case 0xFF:
                    func_00B8E0(0xFF0000FF);
                    break;
                }
                DrawSprite(i * 2 + 0x4E4);
                DrawSprite(i * 2 + 0x4E5);
            }
            status = func_0212B0(i);
            header = func_0212D0(i);
            name_id = i * 4 + 0xDF;
            time_id = i * 4 + 0xE1;
            challenge_id = i * 4 + 0xDE;

            switch (status) {
            case 1: {
                char *name;
                u32 seconds;
                u32 minutes;
                u32 hours;
                const char *format;
                int month;
                int day;
                int year;

                func_010018(func_0161F0(i), &rect, 0.0f);
                func_021A30(i, &rect, 0xFFFFFFFF);
                func_010018(name_id, &rect, 0.0f);
                name = func_01FDD0(header->level, 1);
                func_00D618(0.9f, 0.9f, 0.75f, 0.9f, func_00B5E0(&rect), func_00B610(&rect), 0xB2, name);
                seconds = header->frames / 30;
                minutes = seconds / 60 % 60;
                hours = seconds / 3600;
                if (hours >= 100)
                    hours = 99;
                func_010018(time_id, &rect, 0.0f);
                sprintf(line, D_00108088, func_01F778(0x321), hours, minutes);
                func_00D948(rect.x1, func_00B610(&rect), line, 0.95f, 0.95f);
                month = FromBcd(header->month);
                day = FromBcd(header->day);
                year = FromBcd(header->year);
                format = D_00108098;
                sprintf(line, format, func_01F778(0x322), month, day, year);
                func_00C7A8(rect.x0, func_00B610(&rect), line, 0.95f, 0.95f);
                func_010018(challenge_id, &rect, 0.0f);
                memset(line, 0, sizeof(line));
                memset(part, 0, sizeof(part));
                if (MEMCARD_GetHardcoreModeBit__FUi(i))
                    sprintf(line, D_001080B0, func_01F778(0x324));
                if (header->challenge == 0) {
                    sprintf(part, D_001080B8);
                    strncat(line, part, 64);
                } else {
                    sprintf(part, D_001080C0, func_01F778(0x323), header->challenge);
                    strncat(line, part, 64);
                }
                func_00C510(rect.x0, func_00B610(&rect), line);
                sprintf(line, D_001080C8, header->bolts, func_01F778(0x325));
                func_00D6F0(rect.x1, func_00B610(&rect), line);
                break;
            }
            case 0:
                func_010018(name_id, &rect, 0.0f);
                func_00CFE0(func_00B5E0(&rect), func_00B610(&rect), func_01F778(0xA7C));
                break;
            case 0xFF:
                func_010018(name_id, &rect, 0.0f);
                func_00CFE0(func_00B5E0(&rect), func_00B610(&rect), func_01F778(0xA7D));
                break;
            }
        }
    }
    title = 0x2BA;
    if (D_00030428 != 0) {
        if (D_00030428 == 1)
            title = 0x1DA;
    }
    func_010018(0xEE, &rect, 0.0f);
    func_00CFE0(func_00B5E0(&rect), rect.y1, func_01F778(title));
    if (active) {
        func_010018(0xDD, &rect, 0.0f);
        func_00C510(rect.x0, rect.y1, func_01F778(0x223));
        func_010018(0xDC, &rect, 0.0f);
        func_00C510(rect.x0, rect.y1, func_01F778(0x1CA));
    }
}
