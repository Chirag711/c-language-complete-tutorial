#include <stdio.h>

enum { READ = 1u << 0, WRITE = 1u << 1, EXECUTE = 1u << 2 };

int main(void)
{
    unsigned flags = READ | WRITE;
    flags ^= EXECUTE;
    flags &= ~(unsigned)WRITE;
    printf("read=%u write=%u execute=%u\n",
           (flags & READ) != 0 ? 1u : 0u,
           (flags & WRITE) != 0 ? 1u : 0u,
           (flags & EXECUTE) != 0 ? 1u : 0u);

    unsigned value = 0x1234u;
    unsigned high = (value >> 8) & 0xffu;
    unsigned low = value & 0xffu;
    printf("octets=%02x %02x decoded=%04x\n", high, low, (high << 8) | low);
    return 0;
}
