/* Slot zero is reserved. Return the first inactive module slot. */
typedef struct {
    void *heap;
    int dll;
    int active : 1;
    int padC;
    int thread;
    char rest[0x418 - 0x14];
} tMODULE;

extern tMODULE modules[8];

int func_1E8F838(void) {
    int id;
    for (id = 1; id < 8; ++id) {
        if (!modules[id].active) {
            return id;
        }
    }
    return -1;
}
