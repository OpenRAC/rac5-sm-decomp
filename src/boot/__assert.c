/* Report the failed assertion to the current error stream and abort. */
typedef struct _FILE FILE;

struct _reent {
    int _errno;
    FILE *_stdin;
    FILE *_stdout;
    FILE *_stderr;
};

extern struct _reent *_impure_ptr;
extern int fiprintf(FILE *file, const char *format, ...);
extern void abort(void) __attribute__((noreturn));
extern const char __assert_fmt[];

void __assert(const char *file, int line, const char *assertion)
{
    fiprintf(_impure_ptr->_stderr, __assert_fmt, assertion, file, line);
    abort();
}
