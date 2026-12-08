/* Multiply two unsigned words and shift the product by the low six count bits. */
int mult64andshift(unsigned int left, unsigned int right, int shift)
{
    unsigned long long product = (unsigned long long)left * right;
    return (int)(product >> ((unsigned int)shift & 63));
}
