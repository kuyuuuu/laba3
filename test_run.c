#include <stdio.h>
#include <time.h>
#include "queue.h"
#include "file.h"
#include "sort.h"

int main(int argc, char *argv[])
{
    if (argc == 2 && argv[1][0] != '\0')
    {
        int status = 0;

        Queue queue;
        init_queue(&queue);

        status = load_one_queue(argv[1], &queue, 0);

        if (status == 0)
        {
            printf("An error has occurred.\n\n");
            return 1;
        }

        clock_t time_1 = clock(); 

        status = sort_by_selection(&queue);

        clock_t time_2 = clock(); 

        if (status == 0)
        {
            printf("An error has occurred.\n\n");
            clear_queue(&queue);
            return 1;
        }

        printf("By selection: %f milliseconds\n", (double)(time_2 - time_1) / CLOCKS_PER_SEC * 1000);


        status = load_one_queue(argv[1], &queue, 0);

        if (status == 0)
        {
            printf("An error has occurred.\n\n");
            clear_queue(&queue);
            return 1;
        }

        time_1 = clock(); 

        status = sort_by_hoare(&queue);

        time_2 = clock(); 

        if (status == 0)
        {
            printf("An error has occurred.\n\n");
            clear_queue(&queue);
            return 1;
        }

        printf("By hoare: %f milliseconds\n", (double)(time_2 - time_1) / CLOCKS_PER_SEC * 1000);

        clear_queue(&queue);
        return 0;
    }

    printf("Input error!\n\n");
    return 1;
}