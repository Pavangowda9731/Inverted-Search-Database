#include "inverted_search.h"

int create_Database(hash_t *hash_table , FileList *file_list)
{
     FileList *temp = file_list;
     int flag = 0;
     int found = 0;
     if (file_list == NULL)
    {
        printf("No valid files found.\n");
        return FAILURE;
    }

      // Starting message
     printf("\nCreating Database ... \n");
 
     while (temp != NULL) // open files one by one
    {
        FILE *fp = fopen(temp->filename, "r");
        if (!fp)
        {
            printf("Error: Cannot open file %s\n", temp->filename);
            temp = temp->link;
            continue;
        }

        printf("\nProcessing %s\n", temp->filename);

        char str[30];
        int index;

        while (fscanf(fp, "%s", str) != EOF) // read word by word
        {
            flag = 0;
            found = 0;

            index = tolower(str[0]) - 'a';
            if (index < 0 || index > 25)
            {
                if (isdigit(str[0]))
                    index = 26;
                else
                    index = 27;
            }

        

            if(hash_table[index].link == NULL)
            {
                main_t *M_new = malloc(sizeof(main_t));
                if(M_new == NULL)
                {
                    printf("Memory not allocated for MAIN_NODE!\n");
                    fclose(fp);
                    return FAILURE;
                }

                sub_t *S_new = malloc(sizeof(sub_t));
                if(S_new == NULL)
                {
                    printf("Memory not allocated for SUB_NODE!\n");
                    fclose(fp); 
                    return FAILURE;
                }

                strcpy(M_new->word, str);
                M_new->m_link = NULL;
                M_new->file_count = 1;
                M_new->s_link = S_new;

                strcpy(S_new->filename, temp->filename);
                S_new->word_count = 1;
                S_new->sub_link = NULL;


                hash_table[index].link = M_new;
            } 
            else
            {
                main_t *temp1 = hash_table[index].link;
                main_t *prev = NULL;

                while(temp1 != NULL)
                {
                    if(strcmp(temp1->word,str) == 0)
                    {
                        flag = 1;
                        break;  
                       
                    }
                    else
                    {
                        
                       prev = temp1;
                       temp1 = temp1->m_link;
                        
                    }
                }
                if(!flag)
                {
                    main_t *M_new = malloc(sizeof(main_t));
                        if(M_new == NULL)
                        {
                            printf("Memory not allocated for MAIN_NODE!\n");
                            fclose(fp);
                            return FAILURE;
                        }

                        sub_t *S_new = malloc(sizeof(sub_t));
                        if(S_new == NULL)
                        {
                            printf("Memory not allocated for SUB_NODE!\n");
                            fclose(fp); 
                            return FAILURE;
                        }

                        strcpy(M_new->word, str);
                        M_new->m_link = NULL;
                        M_new->file_count = 1;
                        M_new->s_link = S_new;

                        strcpy(S_new->filename, temp->filename);
                        S_new->word_count = 1;
                        S_new->sub_link = NULL;
                        if (prev == NULL)
                            hash_table[index].link = M_new;   // if no node exists yet
                        else
                            prev->m_link = M_new; 
                }
                else
                {
                    sub_t *temps = temp1->s_link;
                    sub_t *prevs = NULL;
             while(temps != NULL)
              {
                    if(strcmp(temps->filename,temp->filename)== 0)
                    {
                         found = 1;
                         break;
                       
                    }
                    else
                    {
                        prevs = temps;
                        temps = temps->sub_link;
                    }
               }
               if(!found)
               {
                sub_t *S_new = malloc(sizeof(sub_t));
                if(S_new == NULL)
                {
                    printf("Memory not allocated for SUB_NODE!\n");
                    fclose(fp); 
                    return FAILURE;
                }

                strcpy(S_new->filename, temp->filename);
                S_new->word_count = 1;
                S_new->sub_link = NULL;

                if (prevs == NULL)
                    temp1->s_link = S_new;     // add as first subnode
                else
                    prevs->sub_link = S_new;
                (temp1->file_count)++;


               }
               else
               {
                 temps->word_count++;
               }

                }

            }  
           
        }

        fclose(fp);
       temp = temp->link;

    }
     
      return SUCCESS;
}



