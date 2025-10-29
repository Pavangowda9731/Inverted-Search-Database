#include "inverted_search.h"

void load_last_saved_file(char *filename)
{
    FILE *fp = fopen("saved_file.txt", "r");
    if (fp != NULL)
    {
        if (fgets(filename, 100, fp) != NULL)
        {
            filename[strcspn(filename, "\n")] = 0; // remove newline
        }
        fclose(fp);
    }
    else
    {
        strcpy(filename, "backup.txt"); // default
    }
}


int save_Database(hash_t *hash_table, const char *filename)
{
    // Validate filename
    if (filename == NULL || strlen(filename) == 0)
    {
        printf("Invalid filename\n");
        return FAILURE;
    }

    // Ensure filename ends with .txt
    const char *ext = strrchr(filename, '.'); // find last '.'
    if (ext == NULL || strcmp(ext, ".txt") != 0)
    {
        printf("Error: Only .txt files are allowed for saving (given: %s)\n", filename);
        return FAILURE;
    }

    FILE *fp = fopen(filename, "w");
    if (fp == NULL)
    {
        printf("Error: Could not open file '%s' for writing\n", filename);
        return FAILURE;
    }

   // printf("Saving database to : %s\n", filename);

    // Loop through hash table
    for (int i = 0; i < 28; i++)
    {
        //MainNode *mainNode = table[i].link;
        main_t *temp = hash_table[i].link;

        while ( temp!= NULL)
        {
            sub_t *subNode = temp->s_link;

            // Start with #
            fprintf(fp, "#");

            // Write Index, Word, FileCount
            fprintf(fp, "%d;%s;%d;", i, temp->word, temp->file_count);

            // Write subnodes (FileName;WordCount …)
            while (subNode != NULL)
            {
                fprintf(fp, "%s;%d;", subNode->filename, subNode->word_count);
                subNode = subNode->sub_link;
            }

            // End with #
            fprintf(fp, "#\n");

            temp = temp->m_link;
        }
    }

    fclose(fp);
    printf("Database saved successfully to '%s'\n", filename);
    return SUCCESS;
}

// Save the filename passed by caller
void save_last_saved_file(const char *filename)
{
    FILE *fp = fopen("saved_file.txt", "w");
    if (fp != NULL)
    {
        fprintf(fp, "%s\n", filename);
        fclose(fp);
    }
    else
    {
        printf("Could not save saved_last file\n");
    }
}
