#include "main.h"

int is_file_in_hashtable(hash_t *hash, const char *filename)
{
    for (int i = 0; i < SIZE; i++)
    {
        MainNode *mtemp = hash[i].head;
        while (mtemp)
        {
            SubNode *stemp = mtemp->s_link;
            while (stemp)
            {
                if (strcmp(stemp->file_name, filename) == 0)
                    return 1; // found
                stemp = stemp->s_link;
            }
            mtemp = mtemp->m_link;
        }
    }
    return 0; // not found
}

int validate_txt_extension(const char *filename)
{
    const char *dot = strrchr(filename, '.');
    if (!dot || strcmp(dot, ".txt") != 0)
        return FAILURE;
    return SUCCESS;
}

void insert_word_to_hashtable(hash_t *hash_table, char *word, char *filename, int index)
{
    if (!hash_table || !word || !filename)
        return;

    MainNode *mtemp = hash_table[index].head;
    MainNode *mprev = NULL;

    while (mtemp && strcmp(mtemp->word, word) != 0)
    {
        mprev = mtemp;
        mtemp = mtemp->m_link;
    }

    if (mtemp == NULL)
    {
        MainNode *new_main = malloc(sizeof(MainNode));
        if (new_main == NULL)
            return;

        strcpy(new_main->word, word);
        new_main->file_count = 0;
        new_main->m_link = NULL;
        new_main->s_link = NULL;

        if (mprev == NULL)
            hash_table[index].head = new_main;
        else
            mprev->m_link = new_main;

        mtemp = new_main;
    }

    SubNode *stemp = mtemp->s_link;
    SubNode *sprev = NULL;

    while (stemp && strcmp(stemp->file_name, filename) != 0)
    {
        sprev = stemp;
        stemp = stemp->s_link;
    }

    if (stemp == NULL)
    {
        SubNode *new_sub = malloc(sizeof(SubNode));
        if (new_sub == NULL)
            return;

        strcpy(new_sub->file_name, filename);
        new_sub->word_count = 1;
        new_sub->s_link = NULL;

        if (sprev == NULL)
            mtemp->s_link = new_sub;
        else
            sprev->s_link = new_sub;

        mtemp->file_count++;
    }
    else
    {
        stemp->word_count++;
    }
}

void free_file_list(Slist_t **head)
{
    Slist_t *temp = *head, *next;
    while (temp != NULL)
    {
        next = temp->m_link;
        free(temp);
        temp = next;
    }
    *head = NULL;
}

void free_database(hash_t *hash_table)
{
    for (int i = 0; i < SIZE; i++)
    {
        MainNode *mtemp = hash_table[i].head;
        while (mtemp)
        {
            MainNode *mnext = mtemp->m_link;

            SubNode *stemp = mtemp->s_link;
            while (stemp)
            {
                SubNode *snext = stemp->s_link;
                free(stemp);
                stemp = snext;
            }

            free(mtemp);
            mtemp = mnext;
        }
        hash_table[i].head = NULL;
    }
}

int get_index(const char *word)
{
    if (word == NULL || word[0] == '\0')
        return SIZE - 1;

    char ch = word[0];

    if (isupper((unsigned char)ch))
        ch = tolower((unsigned char)ch);

    if (ch >= 'a' && ch <= 'z')
        return ch - 'a';        // 0..25
    if (ch >= '0' && ch <= '9')
        return 26;              // digits bucket
    else
        return 27;                  // symbols/others bucket
}



