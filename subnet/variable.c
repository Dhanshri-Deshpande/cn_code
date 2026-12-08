#include <stdio.h>

int main()
{
    unsigned int a, b, c, d, p, n;
    unsigned int ip[4], net[4];
    unsigned int mask[4];
    unsigned int hosts[100], temp;
    unsigned int bits, block, last[4];
    unsigned int base;
    int i, j, k, x;

    printf("Enter IP/prefix: ");
    scanf("%u.%u.%u.%u/%u", &a, &b, &c, &d, &p);

    if (a > 255 || b > 255 || c > 255 || d > 255 || p > 32)
    {
        printf("Invalid IP");
        return 0;
    }

    ip[0] = a;
    ip[1] = b;
    ip[2] = c;
    ip[3] = d;

    base = p;

    // Calculate original subnet mask using array
    for (i = 0; i < 4; i++)
    {
        if (p >= 8)
        {
            mask[i] = 255;
            p = p - 8;
        }
        else
        {
            mask[i] = (p == 0) ? 0 : (256 - (1 << (8 - p)));
            p = 0;
        }
    }

    // Calculate network ID
    for (i = 0; i < 4; i++)
    {
        net[i] = ip[i] & mask[i];
    }

    printf("Enter number of subnets: ");
    scanf("%u", &n);

    if (n == 0 || n > 100)
    {
        printf("Invalid number of subnets");
        return 0;
    }

    // Input hosts
    for (i = 0; i < n; i++)
    {
        printf("Enter hosts for subnet %d: ", i + 1);
        scanf("%u", &hosts[i]);
    }

    // Sort hosts in descending order
    for (i = 0; i < n; i++)
    {
        for (j = i + 1; j < n; j++)
        {
            if (hosts[i] < hosts[j])
            {
                temp = hosts[i];
                hosts[i] = hosts[j];
                hosts[j] = temp;
            }
        }
    }

    printf("\nSubnet ID\t\tMask\t\t\tFirst IP\t\tLast IP\n");

    for (i = 0; i < n; i++)
    {
        if (hosts[i] == 0)
        {
            printf("Invalid hosts");
            return 0;
        }

        // Find required host bits and block size
        bits = 0;
        block = 1;

        while (block < hosts[i] + 2)
        {
            block = block * 2;
            bits++;
        }

        p = 32 - bits;

        if (p < base || p == 0)
        {
            printf("Not enough IP addresses");
            return 0;
        }

        // Calculate subnet mask using array
        x = p;

        for (j = 0; j < 4; j++)
        {
            if (x >= 8)
            {
                mask[j] = 255;
                x = x - 8;
            }
            else
            {
                mask[j] = (x == 0) ? 0 : (256 - (1 << (8 - x)));
                x = 0;
            }
        }

        // Calculate last address
        for (j = 0; j < 4; j++)
        {
            last[j] = net[j];
        }

        last[3] = last[3] + block - 1;

        for (j = 3; j > 0; j--)
        {
            if (last[j] > 255)
            {
                last[j - 1] = last[j - 1] + last[j] / 256;
                last[j] = last[j] % 256;
            }
        }

        // Print subnet ID
        printf("%u.%u.%u.%u\t", net[0], net[1], net[2], net[3]);

        // Print subnet mask
        printf("%u.%u.%u.%u\t", mask[0], mask[1], mask[2], mask[3]);

        // Print first usable IP
        printf("%u.%u.%u.%u\t",
               net[0], net[1], net[2], net[3] + 1);

        // Print last usable IP
        if (last[3] == 0)
        {
            last[2]--;
            last[3] = 255;
        }

        printf("%u.%u.%u.%u\n",
               last[0], last[1], last[2], last[3] - 1);

        // Move to next subnet
        net[3] = net[3] + block;

        for (j = 3; j > 0; j--)
        {
            if (net[j] > 255)
            {
                net[j - 1] = net[j - 1] + net[j] / 256;
                net[j] = net[j] % 256;
            }
        }
    }

    return 0;
}