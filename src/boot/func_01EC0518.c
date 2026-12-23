/* RAC5 role
 * Symbol: func_01EC0518
 * Name: ReadCardDirectory
 * Kind: descriptive
 * Subsystem: Memory card / Device operations
 * Confidence: high
 * Behavior: Reads up to the given number of entries of an open memory card
 *   directory. In the root it first adds a dot and a double dot, then it asks
 *   the card for four entries at a time and converts them. Returns the number
 *   read or a negative error.
 * Evidence: mcdrvRegisterDevices stores this address in the directory read
 *   slot of the memory card driver. The body calls func_01EBFD88 for the
 *   search, func_01EBFBD8 for the conversion and func_01EBFB60 for errors and
 *   keeps its state in D_01FDB850.
 * Scope: SCUS_976.15, BOOT 0x01EC0518, one placement
 */

/* USA boot 0x01EC0518, 576 bytes. Directory read of the memory card device.
 * The root has no entries of its own for "." and "..", so the driver adds them.
 */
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
    unsigned int mode;
    unsigned int length;
    unsigned int extended_length;
    WordPair first_values;
    unsigned int reserved_14[2];
    WordPair second_values;
    unsigned int reserved_24[7];
} FileStatus;

typedef struct {
    DirectoryRecord parameters;
    unsigned char reserved_18[8];
    char name[32];
} SourceEntry;

typedef struct {
    FileStatus parameters;
    char name[260];
} RuntimeEntry;

typedef struct {
    int port;
    int slot;
    int entries_read;
    int continued;
    char path[0x44];
    int used;
} CardDirectory;

extern CardDirectory D_01FDB850[8];
extern char *strcpy(char *, const char *);
extern int strcmp(const char *, const char *);
extern int func_01EBFB60(int result);
extern void func_01EBFBD8(RuntimeEntry *destination, const SourceEntry *source, int count);
extern int func_01EBFD88(int port, int slot, char *path, int mode, int max_entries,
                         int table_address);
extern const char D_01F26230[];   /* "/" and "*" */

int func_01EC0518(int fd, void *entries, int count)
{
    SourceEntry source[4];
    RuntimeEntry *out = entries;
    int total = 0;
    int wanted;
    int result;

    if ((unsigned int)fd >= 8 || D_01FDB850[fd].used == 0)
        return -9;
    while (count > 0) {
        if (strcmp(D_01FDB850[fd].path, D_01F26230) == 0 && D_01FDB850[fd].entries_read == 0) {
            count--;
            strcpy(out[total].name, ".");
            out[total].parameters.mode |= 0x1000;
            total++;
            D_01FDB850[fd].entries_read++;
        }
        if (count == 0)
            break;
        if (strcmp(D_01FDB850[fd].path, D_01F26230) == 0 && D_01FDB850[fd].entries_read == 1) {
            count--;
            strcpy(out[total].name, "..");
            out[total].parameters.mode |= 0x1000;
            total++;
            D_01FDB850[fd].entries_read++;
        }
        if (count == 0)
            break;
        wanted = count < 5 ? count : 4;
        result = func_01EBFD88(D_01FDB850[fd].port, D_01FDB850[fd].slot, D_01FDB850[fd].path,
                               D_01FDB850[fd].continued, wanted, (int)source);
        if (result < 0)
            return func_01EBFB60(result);
        D_01FDB850[fd].continued = 1;
        func_01EBFBD8(&out[total], source, result);
        total += result;
        count -= result;
        D_01FDB850[fd].entries_read += result;
        if (result < wanted)
            break;
    }
    return total;
}
