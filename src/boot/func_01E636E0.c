/* USA boot memory-card completion. */
typedef struct MemcardCompletionPrefix {
    int result;
    unsigned char unknown_04[0x17];
    unsigned char state_1b;
    unsigned char unknown_1c[5];
    unsigned char convert_result;
} MemcardCompletionPrefix;

extern MemcardCompletionPrefix memcard_completion __asm__("memcard_region");
extern int sceMcConvertError(int command, int result);
extern int MC_SetError__Fi(int error);

void func_01E636E0(void)
{
    if (memcard_completion.convert_result != 0) {
        memcard_completion.convert_result = 0;
        MC_SetError__Fi(sceMcConvertError(15, memcard_completion.result));
    }
    memcard_completion.state_1b = 0;
}
