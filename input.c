#include <stdio.h>
#include "input.h"

struct IntResult get_int_number(char *prompt, int min_value, int max_value)
{   
    IntResult result = {0};                                     
    int count_get = 0;                                                  
    char buffer[100];                                                   
    char c;                                                             

    while (1)                                                           
    {                                                                   
        if (prompt != NULL && prompt[0] != '\0')                        
        {                                                               
            printf("%s", prompt);                                       
        }                                                               
        if (fgets(buffer, sizeof(buffer), stdin) == NULL)               
        {                                                               
            printf("\n");                                               
            return (IntResult){0, 1};                        
        }                                                               
        count_get = sscanf(buffer, "%d %c", &result.value, &c);     
        if (count_get == 1)                                             
        {                                                               
            if (result.value >= min_value && result.value <= max_value) 
            {                                                           
                printf("\n");                                           
                return result;                                          
            }                                                           
        }                                                               
        printf("\n");                                                   
        printf("Incorrect input! Please enter an integer between %d and %d.\n\n", min_value, max_value);                                              
    }
}