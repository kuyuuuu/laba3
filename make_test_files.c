#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100


int main ()
{
    srand((unsigned int)time(NULL));

    for (int i = 0; i < 15; i++)
    {
        char buffer[32];

        snprintf(buffer, sizeof(buffer), "test%d.txt", i);

        FILE *file = fopen(buffer, "w");

        if (file == NULL)
        {
            printf("Fopen error!\n");
            return 1;
        }

        for (int j = 0; j < SIZE + i * 100; j++)
        {
            fprintf(file, "%d ", -10000 + rand() % 20001);
        }

        if (ferror(file))
        {
            fclose(file);
            printf("Ferror!\n");
            return 1;
        }

        if (fclose(file) == EOF)
        {
            printf("Fclose error!\n");
            return 1;
        }
    }

    return 0;
}