/* LEVEL_01:0x159618 -- placement copy of LEVEL_01_13E400.c: forwards the object, its word at +0x58 and the shared record to the effect helper with a full-scale float. */
extern const float D_00207478[];
extern int func_1CFF28(void *object, void *state, const void *parameters, float scale);

void func_159618(char *item)
{
    func_1CFF28(item, *(void **)(item + 0x58), D_00207478, 1.0f);
}
