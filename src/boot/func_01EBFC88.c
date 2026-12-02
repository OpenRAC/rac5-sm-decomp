/* The directory callers provide one destination status and one descriptor. The destination advances by 64 bytes in the loop. Preserve the two aligned word pairs, scalar field widths and exact status values. */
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

extern void *memset(void *dest, int byte, unsigned int size);

void func_01EBFC88(FileStatus *status, const DirectoryRecord *record)
{
    unsigned int extended_length;

    memset(status, 0, sizeof(*status));
    status->first_values = record->first_values;
    status->second_values = record->second_values;
    status->length = record->length;
    extended_length = record->extended_length;
    status->extended_length = extended_length;
    if (extended_length == 0)
        status->mode = 0x11FF;
    else
        status->mode = 0x21B6;
}
