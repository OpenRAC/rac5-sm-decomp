/* Stage the path and up to fifteen argument strings for LoadExecPS2. */
/* USA boot. The sdk991111 route links 272 of 280 bytes and first differs at
 * +0x08. Recover the saved address and cursor lifetimes around the first
 * copy to the argument block.
 */
typedef struct ExecArguments {
    char *paths[16];
    char strings[0];
} ExecArguments;

extern ExecArguments *_kExecArg;
extern int D_01EFF7E0[];
extern void func_01ED8F58(int number, int entry);
extern int func_01ED8F18(void *destination, const void *source, unsigned int size);
extern unsigned int strlen(const char *text);

char *func_01ED8F68(const char *path, int count, const char *const *arguments)
{
    ExecArguments *block = _kExecArg;
    char *start = block->strings;
    char *cursor = start;
    char **slot = block->paths;
    unsigned int length;

    func_01ED8F58(D_01EFF7E0[0], D_01EFF7E0[1]);
    if (count >= 16)
        count = 15;

    func_01ED8F18(slot, &cursor, sizeof(cursor));
    slot++;
    length = strlen(path) + 1;
    func_01ED8F18(cursor, path, length);
    cursor += length;

    if (count > 0) {
        do {
            func_01ED8F18(slot, &cursor, sizeof(cursor));
            slot++;
            count--;
            length = strlen(*arguments) + 1;
            func_01ED8F18(cursor, *arguments, length);
            arguments++;
            cursor += length;
        } while (count != 0);
    }
    return start;
}
