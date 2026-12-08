#include <stdio.h>

int main()
{
    unsigned int a, b, c, d, p, n, bits = 0;
    unsigned int ip, net, block, sid, last;
    int mask[4];
    int i, j, remaining;

    printf("Enter IP/prefix: ");
    scanf("%u.%u.%u.%u/%u", &a, &b, &c, &d, &p);

    if (a > 255 || b > 255 || c > 255 || d > 255 || p > 32)
    {
        printf("Invalid IP\n");
        return 1;
    }

    ip = (a << 24) | (b << 16) | (c << 8) | d;

    printf("Enter number of subnets: ");
    scanf("%u", &n);

    if (n == 0)
    {
        printf("Invalid number of subnets\n");
        return 1;
    }

    while ((1u << bits) < n)
        bits++;

    p = p + bits;

    if (p > 32)
    {
        printf("Too many subnets\n");
        return 1;
    }

    // Calculate subnet mask using array
    remaining = p;

    for (i = 0; i < 4; i++)
    {
        if (remaining >= 8)
        {
            mask[i] = 255;
            remaining = remaining - 8;
        }
        else if (remaining > 0)
        {
            mask[i] = 256 - (1 << (8 - remaining));
            remaining = 0;
        }
        else
        {
            mask[i] = 0;
        }
    }

    // Calculate network address
    unsigned int m = (mask[0] << 24) |
                     (mask[1] << 16) |
                     (mask[2] << 8) |
                      mask[3];

    net = ip & m;

    block = 1u << (32 - p);

    printf("\nSubnet ID\t\tMask\t\t\tFirst IP\t\tLast IP\n");

    for (i = 0; i < n; i++)
    {
        sid = net + i * block;
        last = sid + block - 1;

        printf("%u.%u.%u.%u\t",
               (sid >> 24) & 255,
               (sid >> 16) & 255,
               (sid >> 8) & 255,
               sid & 255);

        printf("%d.%d.%d.%d\t",
               mask[0], mask[1], mask[2], mask[3]);

        printf("%u.%u.%u.%u\t",
               (sid >> 24) & 255,
               (sid >> 16) & 255,
               (sid >> 8) & 255,
               sid & 255);

        printf("%u.%u.%u.%u\n",
               (last >> 24) & 255,
               (last >> 16) & 255,
               (last >> 8) & 255,
               last & 255);
    }

    return 0;
}