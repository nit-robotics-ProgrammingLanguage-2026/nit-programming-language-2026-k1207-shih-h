#include <stdio.h>
#include <string.h>

#define SIZE 10
#define EMPTY -1
#define DELETED -2

int main(void)
{
    int table[SIZE];
    for (int i = 0; i < SIZE; i++) table[i] = EMPTY;

    int q;
    if (scanf("%d", &q) != 1) return 0;

    /* TODO: insert / delete / find をオープンアドレス法(削除フラグ -2)で処理する */
    for (int i = 0; i < q; i++)
    {
        char cmd[16];
        int x;
        if (scanf("%15s %d", cmd, &x) != 2) return 0;

        int h = x % SIZE;

        if (strcmp(cmd, "insert") == 0)
        {
            int exists = 0;
            int first_slot = -1;

            for (int step = 0; step < SIZE; step++)
            {
                int pos = (h + step) % SIZE;
                if (table[pos] == EMPTY)
                {
                    break;
                }
                if (table[pos] == x)
                {
                    exists = 1;
                    break;
                }
                if (table[pos] == DELETED && first_slot == -1)
                {
                    first_slot = pos;
                }
            }

            if (!exists)
            {
                if (first_slot != -1)
                {
                    table[first_slot] = x;
                }
                else
                {
                    for (int step = 0; step < SIZE; step++)
                    {
                        int pos = (h + step) % SIZE;
                        if (table[pos] == EMPTY || table[pos] == DELETED)
                        {
                            table[pos] = x;
                            break;
                        }
                    }
                }
            }
        }
        else if (strcmp(cmd, "delete") == 0)
        {
            for (int step = 0; step < SIZE; step++)
            {
                int pos = (h + step) % SIZE;
                if (table[pos] == EMPTY)
                {
                    break;
                }
                if (table[pos] == x)
                {
                    table[pos] = DELETED;
                    break;
                }
            }
        }
        else if (strcmp(cmd, "find") == 0)
        {
            int found = 0;
            for (int step = 0; step < SIZE; step++)
            {
                int pos = (h + step) % SIZE;
                if (table[pos] == EMPTY)
                {
                    break;
                }
                if (table[pos] == x)
                {
                    found = 1;
                    break;
                }
            }
            printf("%s\n", found ? "FOUND" : "NOT_FOUND");
        }
    }

    return 0;
}