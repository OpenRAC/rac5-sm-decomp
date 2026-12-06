/* USA boot. The pinned GNU link emits 132 of 132 bytes.
   First difference +0x8, 18 differing words.
   Retry with the retail float live ranges across the two butterfly pairs. */
/* Perform the inverse four-point complex butterfly in place. */
void func_1EBA290(float *a) {
    float first_real = a[0];
    float paired_imag = a[7];
    float second_real = a[4];
    float first_imag = a[1];
    float paired_real = a[6];
    float odd_real = a[2];
    float second_imag = a[5];
    float odd_imag = a[3];
    float odd_sum_real = odd_real + paired_real;
    float even_sum_real = first_real + second_real;
    float even_diff_real = first_real - second_real;
    float odd_diff_imag = odd_imag - paired_imag;
    float even_sum_imag = first_imag + second_imag;
    float odd_sum_imag = odd_imag + paired_imag;
    float odd_diff_real = odd_real - paired_real;
    float even_diff_imag = first_imag - second_imag;
    a[0] = even_sum_real + odd_sum_real;
    a[6] = even_diff_real - odd_diff_imag;
    a[4] = even_sum_real - odd_sum_real;
    a[5] = even_sum_imag - odd_sum_imag;
    a[3] = even_diff_imag - odd_diff_real;
    a[2] = even_diff_real + odd_diff_imag;
    a[1] = even_sum_imag + odd_sum_imag;
    a[7] = even_diff_imag + odd_diff_real;
}
