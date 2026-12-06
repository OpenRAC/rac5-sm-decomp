/* Forward a string to the kernel debug channel. */
extern int Deci2Call(int operation, void *arguments);

int kputs(const char *message)
{
    const char *argument = message;
    return Deci2Call(16, &argument);
}
