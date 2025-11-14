#include "main.h"

int create_database(hash_t *hash_table, Slist_t *file_list)
{
    if (file_list == NULL)
    {
        printf("No valid files available to create database.\n");
        return FAILURE;
    }

    printf("\n==============================================\n");
    printf("          CREATING DATABASE\n");
    printf("==============================================\n");

    int files_added = 0;

    Slist_t *temp = file_list;
    while (temp != NULL)
    {
        FILE *fp = fopen(temp->file_name, "r");
        if (fp == NULL)
        {
            printf("Unable to open file : %-20s (Skipped)\n", temp->file_name);
            temp = temp->m_link;
            continue;
        }

        int word_added = 0;
        char word[WORD_SIZE];

        while (fscanf(fp, "%s", word) != EOF)
        {
            // Clean the word (optional: remove punctuation, etc.)
            int index = get_index(word);
            if (index == -1)
                continue;
            
            insert_word_to_hashtable(hash_table, word, temp->file_name, index);
            word_added = 1;
        }

        fclose(fp);

        if (word_added)
        {
            printf("Successfully added from : %-20s\n", temp->file_name);
            files_added++;
        }
        else
        {
            printf(" No words found in file   : %-20s\n", temp->file_name);
        }

        temp = temp->m_link;
    }

    printf("==============================================\n");
    printf("  Total files processed : %d\n", files_added);
    printf("==============================================\n");

    if (files_added == 0)
    {
        printf("Database creation failed, no valid files.\n");
        return FAILURE;
    }

    printf("Database created successfully.\n");
    return SUCCESS;
}
