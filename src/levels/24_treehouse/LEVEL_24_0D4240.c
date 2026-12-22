/* RAC5 role
 * Symbol: func_0D4240
 * Name: GetSubtitleText
 * Kind: inferred
 * Subsystem: Text / Subtitles
 * Confidence: medium
 * Behavior: Returns the text to show for a line of a section at a given
 *   time, or null when nothing is due. func_0D40A8 finds the record; a flag
 *   from func_0D4150 makes the whole text go to one 256-byte buffer. Otherwise
 *   the text is shown for its length times D_001D747C, at least 90 time units,
 *   and texts longer than 80 characters are cut at a sentence end, a comma or
 *   a space so that the piece matching the elapsed time is returned from one
 *   of four rotating 128-byte buffers. The optional output byte tells whether
 *   the whole text was returned.
 * Evidence: func_127FB0 turns the record key into a string, and the split
 *   tests look for a period followed by a space, an exclamation mark, a comma
 *   and a space. That the texts are subtitles is inferred from the timing
 *   rule.
 * Scope: SCUS_976.15, LEVEL_24.REL + 0x0D4240; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_24.REL:0x0D4240 */
typedef unsigned int u32;

typedef struct {
    u32 key;
    u32 start;
} Subtitle;

typedef struct {
    char pad00[0xC];
    int enabled;
} Settings;

typedef struct {
    int count;
    int pad04[2];
    int *first;
} SubtitleTable;

extern Settings *D_001C4C2C;
extern float D_001D747C;
extern unsigned char D_001D7480;
extern Subtitle *D_001D7484;
extern signed char D_001D7488;
extern u32 D_001D748C;
extern u32 D_001D7490;
extern char D_002F90B0[4][128];
extern char D_002F92B0[];
extern SubtitleTable D_002F94C0;

extern u32 func_1BBF50(float);
extern Subtitle *func_0D40A8(int section, int line, u32 time);
extern int func_0D4150(int section, int line, u32 time);
extern char *func_127FB0(int key);
extern char *func_0A1EC8(char *out, const char *text, u32 size);
extern u32 strlen(const char *);

static __inline__ u32 GetDuration(const char *text)
{
    if (text != 0)
        return (int)((float)strlen(text) * D_001D747C);
    return 0;
}

static __inline__ char *StorePiece(const char *text, u32 size)
{
    func_0A1EC8(D_002F90B0[D_001D7488], text, size);
    return D_002F90B0[D_001D7488];
}

char *func_0D4240(int section, int line, u32 time, unsigned char *whole)
{
    int index;
    Subtitle *subtitle;

    time = func_1BBF50((float)time * 30.0f / 30.0f);
    index = line;
    if (D_001C4C2C->enabled == 0)
        return 0;
    if (section >= D_002F94C0.count - 1)
        return 0;
    line += D_002F94C0.first[section];
    if (line >= D_002F94C0.first[section + 1])
        return 0;
    subtitle = func_0D40A8(section, index, time);
    if (subtitle != 0) {
        if (D_001D7484 != subtitle) {
            D_001D7480 = func_0D4150(section, index, time);
            D_001D7484 = subtitle;
        }
        if (D_001D7480 != 0) {
            func_0A1EC8(D_002F92B0, func_127FB0(subtitle->key), 0x100);
            if (whole != 0)
                *whole = 1;
            return D_002F92B0;
        } else {
            char *text = func_127FB0(subtitle->key);
            u32 length = strlen(text);
            u32 duration = GetDuration(text);

            if (duration < 90)
                duration = 90;
            if (time - subtitle->start < duration) {
                u32 start = 0;
                u32 end = length;

                if (end > 80) {
                    u32 begin = 0;
                    u32 sentence = 0;
                    u32 comma = 0;
                    u32 space = 0;
                    u32 stop;
                    u32 before;
                    u32 i;
                    u32 column = 0;

                    for (i = 0; i < length; column++, i++) {
                        if (text[i] == '.' && text[i + 1] == ' ')
                            sentence = i;
                        else if (text[i] == '!')
                            sentence = i;
                        else if (text[i] == ',')
                            comma = i;
                        else if (text[i] == ' ')
                            space = i;
                        if (column - begin >= 80) {
                            u32 cut;

                            if (sentence >= 16)
                                cut = sentence;
                            else if (comma >= 16)
                                cut = comma;
                            else
                                cut = space;
                            if (cut > begin) {
                                if (func_1BBF50(D_001D747C * (float)cut) > time - subtitle->start) {
                                    stop = cut + 1;
                                    goto found;
                                }
                                begin = cut + 1;
                                sentence = 0;
                                comma = 0;
                                space = 0;
                            }
                        }
                    }
                    stop = length;
                found:
                    start = begin;
                    end = stop;
                    before = start - 1;
                    text = StorePiece(text + start, end - before);
                } else {
                    text = StorePiece(text, end + 1);
                }
                D_001D7488 = (D_001D7488 + 1) & 3;
                if (start != D_001D748C || end != D_001D7490) {
                    D_001D748C = start;
                    D_001D7490 = end;
                }
                if (whole != 0)
                    *whole = 0;
                return text;
            }
        }
    }
    if (whole != 0)
        *whole = 0;
    return 0;
}
