#include "inverted_search.h"



int display_Database(hash_t *hash_table)
{
    printf("\n==============================================\n");
    printf("        Displaying Inverted Search Database     \n");
    printf("==============================================\n\n");

    for (int i = 0; i < 28; i++)
    {
        if (hash_table[i].link != NULL)
        {
            main_t *main_temp = hash_table[i].link;

            while (main_temp != NULL)
            {
                // Each field width is carefully chosen for perfect alignment
                printf("[%-2d]         [%-8s]      %d.file(s) :   ", i, main_temp->word, main_temp->file_count);

                sub_t *sub_temp = main_temp->s_link;
                while (sub_temp != NULL)
                {
                    printf("File   :   %-12s :   %dtime(s)", sub_temp->filename, sub_temp->word_count);
                    sub_temp = sub_temp->sub_link;
                    if (sub_temp != NULL)
                        printf("  ");
                }

                printf("\n");
                //printf("\n");
                main_temp = main_temp->m_link;
            }
        }
    }

    printf("\n==============================================\n");
    printf("             End of Database Display            \n");
    printf("==============================================\n");

    return SUCCESS;
}


void print_file_list(FileList *head)
{
    while (head != NULL)
    {
        printf("%s -> ", head->filename);
        head = head->link;
    }
    printf("NULL\n");
}