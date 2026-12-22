/* RAC5 role
 * Symbol: func_12E120
 * Name: LoadLocalisationTable
 * Kind: descriptive
 * Subsystem: Localisation / Loading
 * Confidence: high
 * Behavior: Loads one table of a localisation file. When the record has a
 *   file name it reads the first 0x800 bytes and then the sectors of the
 *   table; otherwise it uses the image that is already in memory. It checks
 *   the tag, copies the format flags, entry count and eight header words, adds
 *   the data address to every entry, marks the table as loaded and passes the
 *   data behind the texts to func_0D8C70 when asked. It repeats until the
 *   table is loaded and returns 1.
 * Evidence: The accepted caller FRONTEND 0x01FFC0 fills the menu string
 *   tables right after this call. func_115E60, func_116010, func_115FC8 and
 *   func_116168 are the accepted file open, read, seek and close functions,
 *   func_12E000 checks the image tag, and func_12E0C0 sets the loaded bit of
 *   the table.
 * Scope: SCUS_976.15, LEVEL_05.REL + 0x12E120; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_05.REL:0x12E120 */
typedef struct {
    unsigned int offset;
    unsigned int size;
    unsigned int ranges_offset;
} TableRecord;

typedef struct {
    char *data;
    unsigned int loaded_mask;
    unsigned char valid;
    char pad09[3];
    unsigned int selected;
    unsigned int entry_count;
    unsigned char has_hash;
    unsigned char has_length;
    unsigned char flag2;
    char pad17;
    unsigned int header[8];
    char *image;
    char *name;
    unsigned int capacity;
} Localisation;

extern char D_00209138[];
extern char D_00209168[];
extern char D_00209170[];
extern char D_00209198[];
extern char D_002091D8[];
extern char D_00209228[];
extern char D_00209230[];

extern void func_12E0F8(void);
extern int func_12DB78(Localisation *loc);
extern int func_115E60(void *name, char *mode);
extern void func_12E0C0(Localisation *loc, unsigned char table, int loaded);
extern int func_116010(void *out, unsigned int size, int count, unsigned int file);
extern int func_12E100(int file);
extern int func_116168(int file);
extern int func_12E000(void *image);
extern int func_12E0A8(Localisation *loc, int table);
extern int func_115FC8(int file, int offset, int origin);
extern void func_0D8C70(const int *source);

int func_12E120(Localisation *loc, unsigned char table, int prepare)
{
    int done = 0;

    do {
        int file = 0;

        ((void (*)(char *message, Localisation *loc))func_12E0F8)(D_00209138, loc);
        if (!func_12DB78(loc)) {
            file = func_115E60(loc->name, D_00209168);
            func_12E0C0(loc, table, 0);
        }
        ((void (*)(char *message, Localisation *loc))func_12E0F8)(D_00209170, loc);
        if (file || func_12DB78(loc)) {
            unsigned int *p;

            if (!func_12DB78(loc)) {
                func_116010(loc->image, 1, 0x800, file);
                func_12E100(file);
                func_116168(file);
            }
            p = (unsigned int *)loc->image;
            loc->valid = 0;
            if (func_12E000(p)) {
                int word;
                unsigned int table_count;
                unsigned int offset;
                unsigned int size;
                unsigned int ranges_offset;
                int i;

                p += 2;
                loc->valid = 1;
                word = *p++;
                loc->has_length = (word >> 1) & 1;
                loc->has_hash = word & 1;
                loc->flag2 = (word >> 2) & 1;
                word = *p++;
                loc->entry_count = (unsigned int)word >> 8;
                table_count = word & 0xFF;
                if (loc->has_hash)
                    p++;
                for (i = 0; i < 8; i++)
                    loc->header[i] = *p++;
                if (loc->has_hash)
                    p++;
                offset = ((TableRecord *)p)[table].offset;
                size = ((TableRecord *)p)[table].size;
                ranges_offset = ((TableRecord *)p)[table].ranges_offset;
                ((void (*)(char *message, Localisation *loc))func_12E0F8)(D_00209198, loc);
                if (size <= loc->capacity) {
                    char *ranges;

                    if (loc->has_length)
                        p += table_count * 4;
                    else
                        p += table_count * 3;
                    if (!func_12DB78(loc))
                        file = func_115E60(loc->name, D_00209168);
                    loc->data = func_12DB78(loc) ? loc->image + offset : (char *)p;
                    ranges = (func_12DB78(loc) ? loc->image + offset : (char *)p) + ranges_offset;
                    p = func_12DB78(loc) ? (unsigned int *)(loc->image + offset) : p;
                    if (file || func_12DB78(loc)) {
                        if (!func_12E0A8(loc, table)) {
                            char *start = (char *)p;
                            unsigned int j;

                            if (!func_12DB78(loc)) {
                                func_115FC8(file, offset & 0xFFFFF800, 2);
                                func_12E100(file);
                                func_116010(start, 1, (size + 0xFFF) & 0xFFFFF800, file);
                                p = (unsigned int *)(start + (offset & 0x7FF));
                                loc->data = (char *)p;
                                ranges = (char *)p + ranges_offset;
                                start = (char *)p;
                                func_12E100(file);
                                func_116168(file);
                            }
                            for (j = 0; j < loc->entry_count; j++) {
                                if (loc->has_hash)
                                    p++;
                                p++;
                                *p = (unsigned int)(loc->data + *p);
                                p++;
                                if (loc->has_length)
                                    p++;
                            }
                            func_12E0C0(loc, table, 1);
                            ((void (*)(char *message, Localisation *loc))func_12E0F8)(D_002091D8, loc);
                            if (prepare && ranges - start != size)
                                func_0D8C70((const int *)ranges);
                        }
                        loc->selected = table;
                        done = 1;
                    }
                }
            } else {
                ((void (*)(char *message, Localisation *loc))func_12E0F8)(D_00209228, loc);
            }
        }
    } while (!done);
    ((void (*)(char *message, Localisation *loc))func_12E0F8)(D_00209230, loc);
    return done;
}
