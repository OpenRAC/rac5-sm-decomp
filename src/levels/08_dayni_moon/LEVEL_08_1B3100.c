/* Restore the matrix stack and drawing state. */
extern void func_0AB208(int bit);
extern void MatrixMode(int mode) __asm__("MatrixMode__Q34scee3Psp3GumQ44scee3Psp2Gu11EMatrixType");
extern void PopMatrix(void) __asm__("PopMatrix__Q34scee3Psp3Gumv");
extern void UpdateMatrix(void) __asm__("UpdateMatrix__Q34scee3Psp3Gumv");

void func_1B3100(int restore)
{
    if (restore) {
        func_0AB208(7);
    }
    MatrixMode(2);
    PopMatrix();
    UpdateMatrix();
    func_0AB208(5);
    func_0AB208(1);
}
