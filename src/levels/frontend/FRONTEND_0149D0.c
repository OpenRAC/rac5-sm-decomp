/* RAC5 role
 * Symbol: func_0149D0
 * Name: GetSubtitleText
 * Kind: inferred
 * Subsystem: Text / Subtitles
 * Confidence: medium
 * Behavior: Returns the text to show for a line of a section at a given
 *   time, or null when nothing is due. func_014838 finds the record; a flag
 *   from func_0148E0 makes the whole text go to one 256-byte buffer. Otherwise
 *   the text is shown for its length times D_0003025C, at least 90 time units,
 *   and texts longer than 80 characters are cut at a sentence end, a comma or
 *   a space so that the piece matching the elapsed time is returned from one
 *   of four rotating 128-byte buffers. The optional output byte tells whether
 *   the whole text was returned.
 * Evidence: func_01F778 turns the record key into a string, and the split
 *   tests look for a period followed by a space, an exclamation mark, a comma
 *   and a space. That the texts are subtitles is inferred from the timing
 *   rule.
 * Scope: SCUS_976.15, FRONTEND.REL + 0x0149D0; 21 complete USA placements
 *   share this behavior
 */

/* FRONTEND.REL:0x0149D0 */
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

extern Settings *D_00027E9C;
extern float D_0003025C;
extern unsigned char D_00030260;
extern Subtitle *D_00030264;
extern signed char D_00030268;
extern u32 D_0003026C;
extern u32 D_00030270;
extern char D_0012D308[4][128];
extern char D_0012D508[];
extern SubtitleTable D_0012D718;

extern u32 func_0240A0(float);
extern Subtitle *func_014838(int section, int line, u32 time);
extern int func_0148E0(int section, int line, u32 time);
extern char *func_01F778(int key);
extern char *func_00B5B0(char *out, const char *text, u32 size);
extern u32 strlen(const char *);

static __inline__ u32 GetDuration(const char *text)
{
    if (text != 0)
        return (int)((float)strlen(text) * D_0003025C);
    return 0;
}

static __inline__ char *StorePiece(const char *text, u32 size)
{
    func_00B5B0(D_0012D308[D_00030268], text, size);
    return D_0012D308[D_00030268];
}

char *func_0149D0(int section, int line, u32 time, unsigned char *whole)
{
    int index;
    Subtitle *subtitle;

    time = func_0240A0((float)time * 30.0f / 30.0f);
    index = line;
    if (D_00027E9C->enabled == 0)
        return 0;
    if (section >= D_0012D718.count - 1)
        return 0;
    line += D_0012D718.first[section];
    if (line >= D_0012D718.first[section + 1])
        return 0;
    subtitle = func_014838(section, index, time);
    if (subtitle != 0) {
        if (D_00030264 != subtitle) {
            D_00030260 = func_0148E0(section, index, time);
            D_00030264 = subtitle;
        }
        if (D_00030260 != 0) {
            func_00B5B0(D_0012D508, func_01F778(subtitle->key), 0x100);
            if (whole != 0)
                *whole = 1;
            return D_0012D508;
        } else {
            char *text = func_01F778(subtitle->key);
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
                                if (func_0240A0(D_0003025C * (float)cut) > time - subtitle->start) {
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
                D_00030268 = (D_00030268 + 1) & 3;
                if (start != D_0003026C || end != D_00030270) {
                    D_0003026C = start;
                    D_00030270 = end;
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
