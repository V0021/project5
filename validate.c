#include "main.h"

int validate_arg(int argc, char *argv[], Slist_t **head)
{
    if (argc < 2)
    {
        printf("Usage: ./a.out <file1> <file2> ...\n");
        return FAILURE;
    }

    printf("\n============================================\n");
    printf("        Validating and Storing Files\n");
    printf("============================================\n");

    for (int i = 1; i < argc; i++)
    {
        // Step 1: Validate .txt extension
        if (validate_txt_extension(argv[i]) == FAILURE)
        {
            printf(" Skipping invalid file (not .txt): %s\n", argv[i]);
            continue;
        }

        // Step 2: Try opening file
        FILE *fp = fopen(argv[i], "r");
        if (fp == NULL)
        {
            printf(" File not found: %s\n", argv[i]);
            continue;
        }

        // Step 3: Check for empty file
        fseek(fp, 0, SEEK_END);
        long size = ftell(fp);
        rewind(fp);

        if (size == 0)
        {
            printf(" Empty file skipped: %s\n", argv[i]);
            fclose(fp);
            continue;
        }

        // Step 4: Create new node
        Slist_t *new = malloc(sizeof(Slist_t));
        strcpy(new->file_name, argv[i]);
        new->m_link = NULL;

        // Step 5: Add to linked list
        if (*head == NULL)
            *head = new;
        else
        {
            Slist_t *temp = *head;
            while (temp->m_link)
                temp = temp->m_link;
            temp->m_link = new;
        }

        printf(" File added successfully: %s\n", argv[i]);
        fclose(fp);
    }

    // Step 6: Print final file list
    if (*head == NULL)
    {
        printf("\n No valid files found.\n");
        return FAILURE;
    }

    printf("\n============================================\n");
    printf("           Files Stored in List\n");
    printf("============================================\n");

    Slist_t *temp = *head;
    while (temp)
    {
        printf("[%s]", temp->file_name);
        if (temp->m_link)
            printf(" -> ");
        else
            printf(" -> NULL\n");
        temp = temp->m_link;
    }

    printf("============================================\n");

    return SUCCESS;
}
