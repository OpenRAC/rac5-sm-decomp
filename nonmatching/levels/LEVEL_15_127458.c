/* USA Giant Clank record refresh in levels 15 and 21. The saved-register
 * order profile with default options links 136/136 bytes and leaves 13
 * differing words at each placement, starting at +0x10. The separate
 * record and payload pointers preserve the update sequence. Reopen with
 * evidence for the signed loop test and its entry scheduling.
 * No matching credit.
 */
/* LEVEL_15:0x127458 -- runs the update pass and the keyed refresh on each of three table records. */
typedef struct {
    char pad_00[0x30];
    char sub_30[0x7C - 0x30];
} Rec;

extern Rec D_0015D414[];
extern unsigned int D_001AFEC0;
extern void func_1268E8(void *a0);
extern void func_13D7D8(void *a0, unsigned int a1);

void func_127458(void)
{
    unsigned int key = (D_001AFEC0 << 16) | 0xA0001044u;
    Rec *row = D_0015D414;
    Rec *end = D_0015D414 + 3;
    char *payload = (char *)row + 0x30;
    for (; row < end; ) {
        func_1268E8(row);
        ++row;
        func_13D7D8(payload, key);
        payload += 0x7c;
    }
}
