/* LEVEL_01:0x13E400 -- forwards the object, its word at +0x58 and the shared record to the effect helper with a full-scale float. */
extern const float D_0021B7A8[];
extern int func_1CFF28(void *object, void *state, const void *parameters, float scale);

void func_13E400(char *item)
{
    func_1CFF28(item, *(void **)(item + 0x58), D_0021B7A8, 1.0f);
}
