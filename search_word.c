#include "inverted_search.h"

int search_Database(hash_t *hash_table, char *search)
{
    if (search == NULL || strlen(search) == 0)
    {
        printf("Invalid word input.\n");
        return FAILURE;
    }

    printf("\nSearching for the word: '%s'\n\n", search);


    int index;
    if (isalpha(search[0]))
        index = tolower(search[0]) - 'a';
    else
        index = 26; // for non-alphabet characters

    main_t *main_temp = hash_table[index].link;

    while (main_temp != NULL)
    {
        if (strcmp(main_temp->word, search) == 0)
        {
          
            printf("╔══════════════════════════════════════╗\n");
            printf("║            Search Result             ║\n");
            printf("╚══════════════════════════════════════╝\n\n");

            printf("Word '%s' found in database.\n", search);
            printf("Appears in %d %s:\n\n", main_temp->file_count,(main_temp->file_count > 1) ? "files" : "file");

            printf("╔════════════════════════╦═════════════╗\n");
            printf("║   File Name            ║    Count    ║\n");
            printf("╠════════════════════════╬═════════════╣\n");

          
            sub_t *sub_temp = main_temp->s_link;
            while (sub_temp != NULL)
            {
                printf("║ %-22s ║ %-11d ║\n", sub_temp->filename, sub_temp->word_count);
                sub_temp = sub_temp->sub_link;
            }

            // Table footer
            printf("╚════════════════════════╩═════════════╝\n\n");
            printf(" !!Search completed successfully!!\n\n");

            return SUCCESS;
        }

        main_temp = main_temp->m_link;
    }

    // If word not found
    printf("Word '%s' not found in the database \n", search);
    return FAILURE;
}