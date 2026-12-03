/* USA LEVEL_02.REL:0x0A0DD0, 104-byte draw callback registration.
 * Pinned GNU EE links 84 bytes and first differs at +0x00.
 * The native body calculates the layer stride for three accesses. The
 * compiler shares that calculation across several accesses. Reopen after
 * recovering the original layer references and callback contract.
 * No matching credit.
 */
typedef struct DrawCallback {
    struct DrawCallback *next;
    void (*function)(int, int);
    int value;
} DrawCallback;
typedef struct {
    DrawCallback *free;
    DrawCallback *heads[0x251];
    char next_layer[0xDC4];
} DrawQueues;

extern DrawQueues D_002B31BC[];

void func_0A0DD0(int slot, void (*function)(int, int), int value, int layer)
{
    DrawCallback *node;

    if (D_002B31BC[layer].free != 0) {
        node = D_002B31BC[layer].free;
        D_002B31BC[layer].free = node->next;
        node->function = function;
        node->value = value;
        node->next = D_002B31BC[layer].heads[slot];
        D_002B31BC[layer].heads[slot] = node;
    }
}
