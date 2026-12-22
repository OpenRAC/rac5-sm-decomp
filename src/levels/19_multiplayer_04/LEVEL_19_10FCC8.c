/* RAC5 role
 * Symbol: func_10FCC8
 * Name: LoadLocalisationTable
 * Kind: descriptive
 * Subsystem: Localisation / Loading
 * Confidence: high
 * Behavior: Loads one table of a localisation file. When the record has a
 *   file name it reads the first 0x800 bytes and then the sectors of the
 *   table; otherwise it uses the image that is already in memory. It checks
 *   the tag, copies the format flags, entry count and eight header words, adds
 *   the data address to every entry, marks the table as loaded and passes the
 *   data behind the texts to func_0C9698 when asked. It repeats until the
 *   table is loaded and returns 1.
 * Evidence: The accepted caller FRONTEND 0x01FFC0 fills the menu string
 *   tables right after this call. func_0FA758, func_0FA908, func_0FA8C0 and
 *   func_0FAA60 are the accepted file open, read, seek and close functions,
 *   func_10FBA8 checks the image tag, and func_10FC68 sets the loaded bit of
 *   the table.
 * Scope: SCUS_976.15, LEVEL_19.REL + 0x10FCC8; 21 complete USA placements
 *   share this behavior
 */

/* LEVEL_19.REL:0x10FCC8 */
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

extern char D_001D0108[];
extern char D_001D0138[];
extern char D_001D0140[];
extern char D_001D0168[];
extern char D_001D01A8[];
extern char D_001D01F8[];
extern char D_001D0200[];

extern void func_10FCA0(void);
extern int func_10F720(Localisation *loc);
extern int func_0FA758(void *name, char *mode);
extern void func_10FC68(Localisation *loc, unsigned char table, int loaded);
extern int func_0FA908(void *out, unsigned int size, int count, unsigned int file);
extern int func_10FCA8(int file);
extern int func_0FAA60(int file);
extern int func_10FBA8(void *image);
extern int func_10FC50(Localisation *loc, int table);
extern int func_0FA8C0(int file, int offset, int origin);
extern void func_0C9698(const int *source);

int func_10FCC8(Localisation *loc, unsigned char table, int prepare)
{
    int done = 0;

    do {
        int file = 0;

        ((void (*)(char *message, Localisation *loc))func_10FCA0)(D_001D0108, loc);
        if (!func_10F720(loc)) {
            file = func_0FA758(loc->name, D_001D0138);
            func_10FC68(loc, table, 0);
        }
        ((void (*)(char *message, Localisation *loc))func_10FCA0)(D_001D0140, loc);
        if (file || func_10F720(loc)) {
            unsigned int *p;

            if (!func_10F720(loc)) {
                func_0FA908(loc->image, 1, 0x800, file);
                func_10FCA8(file);
                func_0FAA60(file);
            }
            p = (unsigned int *)loc->image;
            loc->valid = 0;
            if (func_10FBA8(p)) {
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
                ((void (*)(char *message, Localisation *loc))func_10FCA0)(D_001D0168, loc);
                if (size <= loc->capacity) {
                    char *ranges;

                    if (loc->has_length)
                        p += table_count * 4;
                    else
                        p += table_count * 3;
                    if (!func_10F720(loc))
                        file = func_0FA758(loc->name, D_001D0138);
                    loc->data = func_10F720(loc) ? loc->image + offset : (char *)p;
                    ranges = (func_10F720(loc) ? loc->image + offset : (char *)p) + ranges_offset;
                    p = func_10F720(loc) ? (unsigned int *)(loc->image + offset) : p;
                    if (file || func_10F720(loc)) {
                        if (!func_10FC50(loc, table)) {
                            char *start = (char *)p;
                            unsigned int j;

                            if (!func_10F720(loc)) {
                                func_0FA8C0(file, offset & 0xFFFFF800, 2);
                                func_10FCA8(file);
                                func_0FA908(start, 1, (size + 0xFFF) & 0xFFFFF800, file);
                                p = (unsigned int *)(start + (offset & 0x7FF));
                                loc->data = (char *)p;
                                ranges = (char *)p + ranges_offset;
                                start = (char *)p;
                                func_10FCA8(file);
                                func_0FAA60(file);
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
                            func_10FC68(loc, table, 1);
                            ((void (*)(char *message, Localisation *loc))func_10FCA0)(D_001D01A8, loc);
                            if (prepare && ranges - start != size)
                                func_0C9698((const int *)ranges);
                        }
                        loc->selected = table;
                        done = 1;
                    }
                }
            } else {
                ((void (*)(char *message, Localisation *loc))func_10FCA0)(D_001D01F8, loc);
            }
        }
    } while (!done);
    ((void (*)(char *message, Localisation *loc))func_10FCA0)(D_001D0200, loc);
    return done;
}
