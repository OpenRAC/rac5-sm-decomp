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

extern void *memset(void *, int, unsigned int);
extern char *strcpy(char *, const char *);
extern void func_01EBFC88(FileStatus *, const DirectoryRecord *);

void func_01EBFBD8(RuntimeEntry *destination, const SourceEntry *source, int count)
{
    int index;

    memset(destination, 0, (unsigned int)count * sizeof(*destination));
    for (index = 0; index < count; ++index) {
        strcpy(destination[index].name, source[index].name);
        func_01EBFC88(&destination[index].parameters, &source[index].parameters);
    }
}
