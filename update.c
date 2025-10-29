#include "inverted_search.h"

 

int update_Database(hash_t *hash_table, const char *filename, FileList **file_list)
{
    FILE *fp = fopen(filename, "r");
    if (!fp)
    {
        perror("Error: Cannot open file ");
        return FAILURE;
    }

    int index, file_count, word_count;
    char word[50], file[50];
    char hash;

    while (fscanf(fp, " %c", &hash) == 1)
    {
        if (hash != '#')
        {
            printf("Warning:  entry in backup file (missing starting '#')\n");
            continue; // Skip malformed entry
        }

        if (fscanf(fp, "%d;%49[^;];%d;", &index, word, &file_count) != 3)
        {
            printf("Warning: Invalid entry format in backup file. Skipping...\n");
            int c;
            while ((c = fgetc(fp)) != '\n' && c != EOF)
                ; // skip rest of line
            continue;//This skips the rest of that line (until newline or end of file).
        }

        int hashIndex = get_Hash_Index(word);
        main_t *mainNode = hash_table[hashIndex].link;
        while (mainNode && strcmp(mainNode->word, word) != 0)
            mainNode = mainNode->m_link;

        for (int i = 0; i < file_count; i++)
        {
            if (fscanf(fp, "%49[^;];%d;", file, &word_count) != 2)
            {
                printf("Warning: Incomplete file info for word '%s'. Skipping file...\n", word);
                int c;
                while ((c = fgetc(fp)) != '\n' && c != EOF)
                    ;
                continue;
            }

            if (is_file_in_filelist(file_list, file))
            {
                printf("\nFile '%s' already exists in database\nRemoving from file list...\n", file);
                remove_file_from_list(file_list, file);
            }

            // Insert word occurrences into database
            for (int j = 0; j < word_count; j++)
                insert_word(hash_table, word, file);
        }

        // Skip any extra characters until next line
        int c;
        while ((c = fgetc(fp)) != '\n' && c != EOF)
            ;
    }

    fclose(fp);

    printf("\nDatabase updated successfully from backup file: %s\n", filename);
    return SUCCESS;
}


UsedBackup *used_backups = NULL;
// Function to check if backup file was already used
int is_backup_used(const char *filename)
{
    UsedBackup *temp = used_backups;
    while (temp)
    {
        if (strcmp(temp->filename, filename) == 0)
        {
            return 1; // already used
        }
        temp = temp->next;
    }
    return 0;
}

int is_file_in_filelist(FileList **head, const char *filename)
{
    FileList *temp = *head;
    // Check for duplicates
    while (temp != NULL)
    {
        if (strcmp(temp->filename, filename) == 0)
        {
            return 1;
        }
        temp = temp->link;
    }

    return 0;
}

void remove_file_from_list(FileList **head, const char *filename)
{
    FileList *current = *head;
    FileList *prev = NULL;

    while (current != NULL)
    {
        if (strcmp(current->filename, filename) == 0)
        {
            // Remove from main file list
            if (prev == NULL)
                *head = current->link;
            else
                prev->link = current->link;

          //  printf("Removed file '%s' from file list\n", filename);

            free(current);
            return;
        }
        prev = current;
        current = current->link;
    }
    printf("No file '%s' in the list to remove\n", filename);
}


void insert_word(hash_t *hash_table, const char *word, const char *filename)
{
    if (!hash_table || !word || !filename)
        return;

    int index = get_Hash_Index(word);
    main_t *main_curr = hash_table[index].link;
    main_t *main_prev = NULL;

    // Traverse main list at this index
    while (main_curr != NULL)
    {
        if (strcmp(main_curr->word, word) == 0) // Word found
        {
            sub_t *sub_curr = main_curr->s_link;
             sub_t *sub_prev = NULL;

            // Traverse subnodes (files)
            while (sub_curr != NULL)
            {
                if (strcmp(sub_curr->filename, filename) == 0) // File match
                {
                    sub_curr->word_count++; // increment word count
                    return;
                }
                sub_prev = sub_curr;
                sub_curr = sub_curr->sub_link;
            }

            // File not found → create new subnode
             sub_t *new_sub = (sub_t *)malloc(sizeof( sub_t));
            strcpy(new_sub->filename, filename);
            new_sub->word_count = 1;
            new_sub->sub_link = NULL;

            if (sub_prev)
                sub_prev->sub_link = new_sub;
            else
                main_curr->s_link = new_sub;

            main_curr->file_count++;
            return;
        }
        main_prev = main_curr;
        main_curr = main_curr->m_link;
    }

    // Word not found → create new main node
    main_t *new_main = (main_t *)malloc(sizeof(main_t));
    strcpy(new_main->word, word);
    new_main->file_count = 1;
    new_main->m_link = NULL;

    // Create first subnode
    sub_t *new_sub = (sub_t *)malloc(sizeof(sub_t));
    strcpy(new_sub->filename, filename);
    new_sub->word_count = 1;
    new_sub->sub_link = NULL;

    new_main->s_link = new_sub;

    // Link into hash table
    if (main_prev == NULL)
        hash_table[index].link = new_main;
    else
        main_prev->m_link = new_main;
}

void mark_backup_used(const char *filename)
{
    UsedBackup *newNode = malloc(sizeof(UsedBackup));
    strcpy(newNode->filename, filename);
    newNode->next = used_backups;
    used_backups = newNode;
}

   
 