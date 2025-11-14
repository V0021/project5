#include "main.h"

void search_word(hash_t *hash_table, char *word)
{
    int index = get_index(word);
    MainNode *mtemp = hash_table[index].head;

    while (mtemp)
    {
        if (strcmp(mtemp->word, word) == 0)
        {
            printf("Word '%s' found in %d file(s):\n", word, mtemp->file_count);
            SubNode *stemp = mtemp->s_link;
            while (stemp)
            {
                printf(" → %s (%d times)\n", stemp->file_name, stemp->word_count);
                stemp = stemp->s_link;
            }
            return;
        }
        mtemp = mtemp->m_link;
    }

    printf("Word '%s' not found in database.\n", word);
}
