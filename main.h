#ifndef MAIN_H
#define MAIN_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define SIZE 28
#define WORD_SIZE 30
#define FNAME_SIZE 50
#define SUCCESS 1
#define FAILURE 0

typedef struct SubNode
{
    char file_name[FNAME_SIZE];
    int word_count;
    struct SubNode *s_link;
} SubNode;

typedef struct MainNode
{
    char word[WORD_SIZE];
    int file_count;
    struct SubNode *s_link;
    struct MainNode *m_link;
} MainNode;

typedef struct hash
{
    int index;
    MainNode *head;
} hash_t;

typedef struct Slist
{
    char file_name[FNAME_SIZE];
    struct Slist *m_link;
} Slist_t;

// Function prototypes
int validate_arg(int argc, char *argv[], Slist_t **head);
int validate_txt_extension(const char *filename);
int create_database(hash_t *hash_table, Slist_t *head);
int update_database(hash_t *hash_table, char *filename, Slist_t **file_list);
void display_database(hash_t *hash_table);
void save_database(hash_t *hash_table, char *filename);
void search_word(hash_t *hash_table, char *word);

// Helper and utility functions
int get_index(const char *word);
void insert_word_to_hashtable(hash_t *hash_table, char *word, char *filename, int index);
int is_file_in_hashtable(hash_t *hash_table, const char *filename);

// Memory management
void free_file_list(Slist_t **head);
void free_database(hash_t *hash_table);

#endif
