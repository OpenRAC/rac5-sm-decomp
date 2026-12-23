/* RAC5 role
 * Symbol: func_01EC0960
 * Name: GetCardFileStatus
 * Kind: descriptive
 * Subsystem: Memory card / Device operations
 * Confidence: high
 * Behavior: Fills a 64-byte status record for a memory card path. The root
 *   directory only gets a directory mark; any other path is looked up on the
 *   card. Returns 0, -2 when the path is missing, too long or deeper than two
 *   levels, or another negative error.
 * Evidence: mcdrvRegisterDevices stores this address in the status query
 *   slot of the memory card driver. The body calls func_01EBFDB8,
 *   func_01EBFAB8, func_01EBFD88 for one entry and func_01EBFC88 for the
 *   conversion.
 * Scope: SCUS_976.15, BOOT 0x01EC0960, one placement
 */

/* USA boot 0x01EC0960, 232 bytes. */
typedef struct {
    unsigned int first;
    unsigned int second;
} WordPair;

typedef struct {
    WordPair first_values;
    WordPair second_values;
    unsigned int extended_length;
    unsigned short length;
} DirectoryRecord;

typedef struct {
    DirectoryRecord parameters;
    unsigned char reserved_18[8];
    char name[32];
} SourceEntry;

typedef struct {
    unsigned int mode;
    unsigned int length;
    unsigned int extended_length;
    WordPair first_values;
    unsigned int reserved_14[2];
    WordPair second_values;
    unsigned int reserved_24[7];
} FileStatus;

extern void *memset(void *, int, unsigned int);
extern int strcmp(const char *, const char *);
extern int func_01EBFAB8(const signed char *path);
extern int func_01EBFB60(int result);
extern void func_01EBFC88(FileStatus *status, const DirectoryRecord *record);
extern int func_01EBFD88(int port, int slot, char *path, int mode, int max_entries,
                         int table_address);
extern int func_01EBFDB8(const char *path, char *card_path);
extern const char D_01F261B8[];   /* "/" */

int func_01EC0960(const char *path, void *stat)
{
    SourceEntry entry;
    char card_path[72];
    FileStatus *status = stat;
    int count;

    if (func_01EBFDB8(path, card_path) == 0)
        return -2;
    if (func_01EBFAB8((const signed char *)card_path) >= 3)
        return -2;
    if (strcmp(card_path, D_01F261B8) == 0) {
        memset(status, 0, sizeof(*status));
        status->mode |= 0x1000;
        return 0;
    }
    count = func_01EBFD88(path[2] - '0', path[3] - '0', card_path, 0, 1, (int)&entry);
    if (count < 0)
        return func_01EBFB60(count);
    if (count == 0)
        return -2;
    func_01EBFC88(status, &entry.parameters);
    return 0;
}
