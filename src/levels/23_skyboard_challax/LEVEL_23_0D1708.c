/* RAC5 role
 * Symbol: func_0D1708
 * Name: GetSubtitleText
 * Kind: inferred
 * Subsystem: Text / Subtitles
 * Confidence: medium
 * Behavior: Returns the text to show for a line of a section at a given
 *   time, or null when nothing is due. func_0D1570 finds the record; a flag
 *   from func_0D1618 makes the whole text go to one 256-byte buffer. Otherwise
 *   the text is shown for its length times D_001D9BFC, at least 90 time units,
 *   and texts longer than 80 characters are cut at a sentence end, a comma or
 *   a space so that the piece matching the elapsed time is returned from one
 *   of four rotating 128-byte buffers. The optional output byte tells whether
 *   the whole text was returned.
 * Evidence: func_123C28 turns the record key into a string, and the split
 *   tests look for a period followed by a space, an exclamation mark, a comma
 *   and a space. That the texts are subtitles is inferred from the timing
 *   rule.
 * Scope: SCUS_976.15, LEVEL_23.REL + 0x0D1708; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_23.REL:0x0D1708 */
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

extern Settings *D_001C73AC;
extern float D_001D9BFC;
extern unsigned char D_001D9C00;
extern Subtitle *D_001D9C04;
extern signed char D_001D9C08;
extern u32 D_001D9C0C;
extern u32 D_001D9C10;
extern char D_002FE630[4][128];
extern char D_002FE830[];
extern SubtitleTable D_002FEA40;

extern u32 func_1BE6B8(float);
extern Subtitle *func_0D1570(int section, int line, u32 time);
extern int func_0D1618(int section, int line, u32 time);
extern char *func_123C28(int key);
extern char *func_09F3C0(char *out, const char *text, u32 size);
extern u32 strlen(const char *);

static __inline__ u32 GetDuration(const char *text)
{
    if (text != 0)
        return (int)((float)strlen(text) * D_001D9BFC);
    return 0;
}

static __inline__ char *StorePiece(const char *text, u32 size)
{
    func_09F3C0(D_002FE630[D_001D9C08], text, size);
    return D_002FE630[D_001D9C08];
}

char *func_0D1708(int section, int line, u32 time, unsigned char *whole)
{
    int index;
    Subtitle *subtitle;

    time = func_1BE6B8((float)time * 30.0f / 30.0f);
    index = line;
    if (D_001C73AC->enabled == 0)
        return 0;
    if (section >= D_002FEA40.count - 1)
        return 0;
    line += D_002FEA40.first[section];
    if (line >= D_002FEA40.first[section + 1])
        return 0;
    subtitle = func_0D1570(section, index, time);
    if (subtitle != 0) {
        if (D_001D9C04 != subtitle) {
            D_001D9C00 = func_0D1618(section, index, time);
            D_001D9C04 = subtitle;
        }
        if (D_001D9C00 != 0) {
            func_09F3C0(D_002FE830, func_123C28(subtitle->key), 0x100);
            if (whole != 0)
                *whole = 1;
            return D_002FE830;
        } else {
            char *text = func_123C28(subtitle->key);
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
                                if (func_1BE6B8(D_001D9BFC * (float)cut) > time - subtitle->start) {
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
                D_001D9C08 = (D_001D9C08 + 1) & 3;
                if (start != D_001D9C0C || end != D_001D9C10) {
                    D_001D9C0C = start;
                    D_001D9C10 = end;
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
