/* Allocate the callback's resource pool and initialize its configuration. */
typedef struct {
    unsigned int key;
    void *entries;
    int count;
} TablePool;

extern unsigned int D_0023F768;
extern TablePool D_002D6810;
extern char D_001C81A8[];
extern void *func_0EF918(int alignment, int size, int zero, char *file, int line);
extern void func_08DAF0(void *entries, int count, int format, float minimum, float maximum);
