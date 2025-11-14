#include "main.h"

int main(int argc, char *argv[])
{
    hash_t hash_table[SIZE];
    for (int i = 0; i < SIZE; i++)
    {
        hash_table[i].index = i;
        hash_table[i].head = NULL;
    }

    Slist_t *file_list = NULL;
    int db_created = 0;
    int db_updated = 0;
    int db_saved = 0;
    char last_saved_file[100] = "backup.txt";

    // Validate and store filenames
    if (validate_arg(argc, argv, &file_list) == FAILURE)
    {
        printf("No valid input files. Exiting.\n");
        return FAILURE;
    }

    int choice;
    while (1)
    {
        printf("\n=========================================\n");
        printf("          INVERTED SEARCH MENU\n");
        printf("=========================================\n");
        printf("1. Create Database\n");
        printf("2. Display Database\n");
        printf("3. Search Word\n");
        printf("4. Save Database\n");
        printf("5. Update Database\n");
        printf("6. Exit\n");
        printf("-----------------------------------------\n");
        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1)
        {
            int ch; while ((ch = getchar()) != '\n' && ch != EOF);
            printf("Invalid input.\n");
            continue;
        }
        getchar(); 

        switch (choice)
        {
        case 1: // CREATE DATABASE
        {
            if (db_created)
            {
                printf("Database already created. Cannot create again.\n");
            }
            else if (db_updated)
            {
                printf("\nDatabase was updated earlier. Now only new files will be added.\n");

                Slist_t *filtered_list = NULL;
                Slist_t *temp = file_list;

                while (temp)
                {
                    if (is_file_in_hashtable(hash_table, temp->file_name) == 0)
                    {
                        Slist_t *new = malloc(sizeof(Slist_t));
                        strcpy(new->file_name, temp->file_name);
                        new->m_link = NULL;

                        if (filtered_list == NULL)
                            filtered_list = new;
                        else
                        {
                            Slist_t *t = filtered_list;
                            while (t->m_link)
                                t = t->m_link;
                            t->m_link = new;
                        }
                    }
                    else
                    {
                        printf("Skipping existing file: %s\n", temp->file_name);
                    }
                    temp = temp->m_link;
                }

                if (filtered_list == NULL)
                {
                    printf("No new files found to add.\n");
                }
                else if (create_database(hash_table, filtered_list) == SUCCESS)
                {
                    printf("New files added successfully.\n");
                    db_created = 1;
                }
                else
                {
                    printf("Failed to add new files.\n");
                }

                free_file_list(&filtered_list);

            }
            else
            {
                if (create_database(hash_table, file_list) == SUCCESS)
                {
                    printf("Database created successfully.\n");
                    db_created = 1;
                }
                else
                {
                    printf("Failed to create database.\n");
                }
            }
            break;
        }

        case 2: // DISPLAY DATABASE
            if (!db_created && !db_updated)
                printf("Database not created or updated yet.\n");
            else
                display_database(hash_table);
            break;

        case 3: // SEARCH WORD
        {
            if (!db_created && !db_updated)
            {
                printf("Database not created or updated yet.\n");
                break;
            }
            char word[30];
            printf("Enter word to search: ");
            scanf("%s", word);
            search_word(hash_table, word);
            break;
        }

        case 4: // SAVE DATABASE
        {
            if (!db_created && !db_updated)
            {
                printf("No database to save.\n");
                break;
            }
            char save_file[100];
            printf("Enter filename to save (.txt): ");
            scanf("%s", save_file);
            if (validate_txt_extension(save_file) == FAILURE)
            {
                printf("Invalid file extension.\n");
                break;
            }
            save_database(hash_table, save_file);
            strcpy(last_saved_file, save_file);
            db_saved = 1;
            printf("Database saved to '%s'.\n", save_file);
            break;
        }

        case 5: // UPDATE DATABASE
        {
            if (db_created)
            {
                printf("Database already created. Cannot update now.\n");
                break;
            }
            if (db_updated)
            {
                printf("Database already updated. Cannot update again.\n");
                break;
            }

            char update_file[100];
            printf("Enter filename to update (.txt): ");
            scanf("%s", update_file);
            if (validate_txt_extension(update_file) == FAILURE)
            {
                printf("Invalid file extension.\n");
                break;
            }

            if (update_database(hash_table, update_file, &file_list) == SUCCESS)
            {
                printf("Database updated successfully from '%s'.\n", update_file);
                db_updated = 1;
            }
            else
            {
                printf("Failed to update database.\n");
            }
            break;
        }

        case 6:
            printf("Exiting...\n");

            free_database(hash_table);
            free_file_list(&file_list);

            return 0;

        default:
            printf("Invalid choice.\n");
        }
    }
}
