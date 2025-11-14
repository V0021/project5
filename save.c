#include "main.h"

void save_database(hash_t *hash_table, char *filename)
{
    FILE *fp = fopen(filename, "w");
    if (fp == NULL)
    {
        printf("Error: Unable to open file %s for saving.\n", filename);
        return;
    }

    int data_found = 0;

    for (int i = 0; i < SIZE; i++)  // covers 0–27
    {
        MainNode *temp = hash_table[i].head;

        while (temp != NULL)
        {
            data_found = 1;
            fprintf(fp, "#%d;%s;%d;", i, temp->word, temp->file_count);

            SubNode *sub = temp->s_link;
            while (sub != NULL)
            {
                fprintf(fp, "%s;%d;", sub->file_name, sub->word_count);
                sub = sub->s_link;
            }

            fprintf(fp, "#\n");
            temp = temp->m_link;
        }
    }

    fclose(fp);

    if (data_found)
        printf("Database saved successfully to %s\n", filename);
    else
        printf(" Database is empty.\n");
}
