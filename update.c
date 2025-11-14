#include "main.h"

int update_database(hash_t *hash_table, char *filename, Slist_t **file_list)
{
    FILE *fp = fopen(filename, "r");
    if (fp == NULL)
    {
        printf("Error: Unable to open file %s\n", filename);
        return FAILURE;
    }

    printf("\nUpdating Database from %s...\n", filename);

    char line[512];
    while (fgets(line, sizeof(line), fp))
    {
        if (line[0] != '#')
            continue;

        char *token = strtok(line, ";");
        if (!token)
            continue;

        token++; // skip '#'
        int index = atoi(token);

        char *word = strtok(NULL, ";");
        if (!word)
            continue;

        char *filecount_str = strtok(NULL, ";");
        if (!filecount_str)
            continue;
        int file_count = atoi(filecount_str);

        for (int i = 0; i < file_count; i++)
        {
            char *fname = strtok(NULL, ";");
            char *wcount_str = strtok(NULL, ";");

            if (fname && wcount_str)
            {
                int wcount = atoi(wcount_str);
                for (int j = 0; j < wcount; j++) // insert word multiple times
                    insert_word_to_hashtable(hash_table, word, fname, index);
            }
        }
    }

    fclose(fp);
    printf("Database updated successfully from formatted file.\n");
    return SUCCESS;
}
