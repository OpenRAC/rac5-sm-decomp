/* USA boot, 0x01ED9088. Stage the executable path and arguments before
 * resetting the TLB and handing off to the loader syscall.
 */
typedef struct ExecArguments {
    char *paths[16];
    char strings[0];
} ExecArguments;

extern ExecArguments *_kExecArg;
extern char *func_01ED8F68(const char *path, int count, const char *const *arguments);
extern void func_01ED9080(void);
extern void _LoadExecPS2(const char *path, int count, char **arguments);

void LoadExecPS2(const char *path, int count, const char *const *arguments)
{
    char *staged_path = func_01ED8F68(path, count, arguments);

    func_01ED9080();
    _LoadExecPS2(staged_path, count, &_kExecArg->paths[1]);
}
