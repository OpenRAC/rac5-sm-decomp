/* USA LEVEL_01.REL:0x02D130, 148 bytes.
 * Loads two cache indices and resolves two sound asset IDs.
 * Pinned GNU EE -O2 -G0 links the complete representative body exactly.
 * Reopen after the module-local bindings and the two cache-index return
 * contracts are reviewed. The other 19 default links differ from +0x14.
 */

typedef struct {
    unsigned char pad_00[0x30];
    unsigned int index_30;
    unsigned char pad_34[0x7C];
    unsigned int index_b0;
} ResourceIndices;

extern const ResourceIndices D_00297DC0;
extern int D_001F4554;
extern int D_001F4558;
extern void *D_001F4560;
extern void *D_001F4564;

extern int func_07A5A0(unsigned int, unsigned int, unsigned int,
                       unsigned int, unsigned int, unsigned int);
extern int func_02E208(unsigned int, unsigned int, unsigned int,
                       unsigned int, unsigned int, unsigned int);
extern int func_12A068(unsigned int asset_id);

void func_02D130(void)
{
    const ResourceIndices *indices = &D_00297DC0;
    int result;

    result = func_07A5A0(0x1E, indices->index_30, 0, 0, 0, 1);
    D_001F4554 = result;
    result = func_02E208(0x1F, indices->index_b0, 0, 0, 0, 3);
    D_001F4558 = result;
    result = func_12A068(0x7B0462D2u);
    D_001F4560 = (void *)result;
    result = func_12A068(0x55FE9F6Fu);
    D_001F4564 = (void *)result;
}
