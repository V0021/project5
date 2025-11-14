#include "main.h"

void display_database(hash_t *hash_table)
{
    printf("==============================================\n");
    printf("        Displaying Inverted Search Database\n");
    printf("==============================================\n\n");

    int empty = 1;

    for (int i = 0; i < SIZE; i++)  // SIZE = 28
    {
        if (hash_table[i].head != NULL)
        {
            empty = 0;
            MainNode *main_temp = hash_table[i].head;

            while (main_temp != NULL)
            {
                // Label for index type
                const char *index_label;
                if (i < 26)
                    index_label = "a-z";
                else if (i == 26)
                    index_label = "digit";
                else
                    index_label = "symbol";

                // Formatted output
                printf("[ %2d ]   [%-8s]   %d.file(s) :  ",
                    i, main_temp->word, main_temp->file_count);

                SubNode *sub_temp = main_temp->s_link;
                while (sub_temp != NULL)
                {
                    printf("%-12s :   %dtime(s)",
                        sub_temp->file_name, sub_temp->word_count);

                    sub_temp = sub_temp->s_link;
                    if (sub_temp != NULL)
                        printf("  ");
                }

                printf("\n");
                main_temp = main_temp->m_link;
            }
        }
    }

    if (empty)
        printf("Database is empty. Nothing to display.\n");

}
