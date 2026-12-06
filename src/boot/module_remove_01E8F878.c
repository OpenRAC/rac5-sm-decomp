/* Reset one module record and mark its thread ID as unused. */
typedef struct {
    void *heap;
    int dll;
    int active : 1;
    int padC;
    int thread;
    char rest[0x418 - 0x14];
} tMODULE;

extern tMODULE modules[8];
extern const char D_01F1FD80[];
extern const char D_01F1FD98[];
extern const char D_01F1FDA8[];
extern void __assert(const char *file, int line, const char *expression);
extern void *memset(void *area, int value, unsigned int count);

void module_remove_01E8F878(int id) {
    if (id < 0) {
        __assert(D_01F1FD80, 334, D_01F1FD98);
    }
    if (id >= 8) {
        __assert(D_01F1FD80, 335, D_01F1FDA8);
    }
    memset(&modules[id], 0, sizeof(modules[id]));
    modules[id].thread = -1;
}
