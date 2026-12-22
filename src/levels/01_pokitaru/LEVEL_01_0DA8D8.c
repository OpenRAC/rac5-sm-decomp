/* RAC5 role
 * Symbol: func_0DA8D8
 * Name: GetSubtitleText
 * Kind: inferred
 * Subsystem: Text / Subtitles
 * Confidence: medium
 * Behavior: Returns the text to show for a line of a section at a given
 *   time, or null when nothing is due. func_0DA740 finds the record; a flag
 *   from func_0DA7E8 makes the whole text go to one 256-byte buffer. Otherwise
 *   the text is shown for its length times D_002067FC, at least 90 time units,
 *   and texts longer than 80 characters are cut at a sentence end, a comma or
 *   a space so that the piece matching the elapsed time is returned from one
 *   of four rotating 128-byte buffers. The optional output byte tells whether
 *   the whole text was returned.
 * Evidence: func_1324B0 turns the record key into a string, and the split
 *   tests look for a period followed by a space, an exclamation mark, a comma
 *   and a space. That the texts are subtitles is inferred from the timing
 *   rule.
 * Scope: SCUS_976.15, LEVEL_01.REL + 0x0DA8D8; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_01.REL:0x0DA8D8 */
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

extern Settings *D_001F3FAC;
extern float D_002067FC;
extern unsigned char D_00206800;
extern Subtitle *D_00206804;
extern signed char D_00206808;
extern u32 D_0020680C;
extern u32 D_00206810;
extern char D_0032D1F0[4][128];
extern char D_0032D3F0[];
extern SubtitleTable D_0032D600;

extern u32 func_1EB278(float);
extern Subtitle *func_0DA740(int section, int line, u32 time);
extern int func_0DA7E8(int section, int line, u32 time);
extern char *func_1324B0(int key);
extern char *func_0A8650(char *out, const char *text, u32 size);
extern u32 strlen(const char *);

static __inline__ u32 GetDuration(const char *text)
{
    if (text != 0)
        return (int)((float)strlen(text) * D_002067FC);
    return 0;
}

static __inline__ char *StorePiece(const char *text, u32 size)
{
    func_0A8650(D_0032D1F0[D_00206808], text, size);
    return D_0032D1F0[D_00206808];
}

char *func_0DA8D8(int section, int line, u32 time, unsigned char *whole)
{
    int index;
    Subtitle *subtitle;

    time = func_1EB278((float)time * 30.0f / 30.0f);
    index = line;
    if (D_001F3FAC->enabled == 0)
        return 0;
    if (section >= D_0032D600.count - 1)
        return 0;
    line += D_0032D600.first[section];
    if (line >= D_0032D600.first[section + 1])
        return 0;
    subtitle = func_0DA740(section, index, time);
    if (subtitle != 0) {
        if (D_00206804 != subtitle) {
            D_00206800 = func_0DA7E8(section, index, time);
            D_00206804 = subtitle;
        }
        if (D_00206800 != 0) {
            func_0A8650(D_0032D3F0, func_1324B0(subtitle->key), 0x100);
            if (whole != 0)
                *whole = 1;
            return D_0032D3F0;
        } else {
            char *text = func_1324B0(subtitle->key);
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
                                if (func_1EB278(D_002067FC * (float)cut) > time - subtitle->start) {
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
                D_00206808 = (D_00206808 + 1) & 3;
                if (start != D_0020680C || end != D_00206810) {
                    D_0020680C = start;
                    D_00206810 = end;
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
