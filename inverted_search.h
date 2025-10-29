#ifndef INVERTED_SEARCH_H
#define INVERTED_SEARCH_H

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct main_node main_t;
typedef struct sub_node sub_t;

// Hash table structure storing words and their linked list
typedef struct hash_table
{
    int index;
    main_t *link;

}hash_t;

// Main node structure representing a word and the files containing it
typedef struct main_node
{
    char word[100];
    main_t *m_link;
    int file_count;
    sub_t *s_link;
}main_t;

// Sub node structure representing occurrences of the word in a file
typedef struct sub_node
{
    char filename[100];
    int word_count;
    sub_t *sub_link;
}sub_t;

// Linked list structure to manage file names
typedef struct FileList
{
    char filename[20];     // File name
    struct FileList *link; // Pointer to next file in list
} FileList;

// Used to track backup files that have been processed already
typedef struct UsedBackup
{
    char filename[100];      // Backup file name
    struct UsedBackup *next; // Pointer to next used backup
} UsedBackup;




#define SUCCESS 1
#define FAILURE 0
#define FILE_EMPTY -1

// ================== Function Prototypes ==================
 

// Validation functions
int validate_file(const char *filename);                            // Check if file is valid

int read_validate(int argc, char **argv, FileList **file_list); // Parse and validate input files

int create_Database(hash_t *hash_table, FileList *file_list);

int insert_file(FileList **head, const char *filename);

int display_Database(hash_t *hash_table);

void print_file_list(FileList *head);

int search_Database(hash_t *hash_table, char *search);

int save_Database(hash_t *hash_table, const char *filename);

void load_last_saved_file(char *filename);

void save_last_saved_file(const char *filename);

int search_and_select_word(hash_t *hash_table, const char *prefix);

void free_FileList(FileList *head);

void free_Database(hash_t *hash_table, int size);

int update_Database(hash_t *hash_table, const char *filename, FileList **file_list);

int is_backup_used(const char *filename);

int is_file_in_filelist(FileList **head, const char *filename);

void remove_file_from_list(FileList **head, const char *filename);

void insert_word(hash_t *hash_table, const char *word, const char *filename);


void mark_backup_used(const char *filename);


int get_Hash_Index(const char *word);

int validate_backup_file(char *filename);

void free_FileList(FileList *head);
#endif