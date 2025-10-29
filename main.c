/*   AUTHOR : Pavan Kumar AS
     Batch_id : 25017D
=============================================================================================================================================*/

#include "inverted_search.h"

#define SIZE 28
int main(int argc, char *argv[])
{
    
    hash_t hash_table[28];
    for (int i = 0; i < 28; i++)
    {
        hash_table[i].index = i;
        hash_table[i].link = NULL;
    }
    int db_created = 0;
    int db_saved = 0;  
    char last_saved_file[100];

    if (argc < 2)
    {
        printf("Usage: %s <file1> [file2] [file3] ...\n", argv[0]);
        return 1;
    }

    FileList *file_list = NULL;

    // Validate and store files into file_list
    if (read_validate(argc, argv, &file_list) == FAILURE)
    {
        printf(" !! Some files failed to process. Continuing with valid files !!\n");
    }
 

    if (file_list == NULL) 
    {
        printf("\nNo valid files to process. Database creation Failed.\n");
        return FAILURE;
    }
    //print the prompt
    printf("\nFile list is : \n");
    print_file_list(file_list);
    
   int choice;
   
    while (1)
    {
        printf("\n┌──────────────────────────────────────┐\n");
        printf("│           Inverted Search Menu       │\n");
        printf("├────┬─────────────────────────────────┤\n");
        printf("│ 1  │ Create Database                 │\n");
        printf("│ 2  │ Display Database                │\n");
        printf("│ 3  │ Search  Word in Database        │\n");
        printf("│ 4  │ Search  character in Database   │\n");
        printf("│ 5  │ Save Database                   │\n");
        printf("│ 6  │ Update Database                 │\n");
        printf("│ 7  │ Exit                            │\n");
        printf("└────┴─────────────────────────────────┘\n");
        printf("Enter your choice: ");

        scanf("%d", &choice);
        getchar(); // consume newline
        switch(choice)
        {

           case 1:
                if(db_created)
                {
                    printf("\nDatabase already created....\n");
                }
                else
                {
                    if (create_Database(hash_table, file_list) == SUCCESS)
                    {
                        printf("\n Database creation Successful!\n");
                        db_created = 1;
                    }
                    else
                    {
                        printf("\n Database creation Failed!\n");
                    }
                }
              break;

            
            case 2:
            if (!db_created)
            {
                printf("Database not created | Updated yet. Nothing to display\n");
                break;
            }
            if (display_Database(hash_table) != SUCCESS)
            {
                printf("\nDisplaying the Database failed\n");
                break;
            }
            printf("\nDatabase Displayed successfully\n");
            break;

                
            case 3:
            if (!db_created)
            {
                printf("Database not created yet. Please create it first\n");
                break;
            }
            char search[30];
            printf("Enter the word to search : ");
            scanf("%s",search);

            if (search_Database(hash_table,search) != SUCCESS)
            {
                // printf("\nFailed Searching\n");
                break;
            }
            printf("\n Displayed successfully\n");
            break;


            case 4: // Partial / prefix search
            {
            if (!db_created)
            {
                printf(" Database not created yet. Cannot search.\n");
                break;
            }

            char prefix[50];
            printf("Enter starting characters to search (or press Enter to show all words): ");

            fgets(prefix, sizeof(prefix), stdin);

         
            size_t len = strlen(prefix);
            if (len > 0 && prefix[len - 1] == '\n')
                prefix[len - 1] = '\0'; // empty string if user pressed Enter

           
            if (search_and_select_word(hash_table, prefix) != SUCCESS)
            {
                printf(" Search failed or no matching words found.\n");
            }
            else
            {
                printf("\nPrefix search and selection completed successfully\n");
            }
            break;
           }


            case 5:
            {
                if (!db_created)
                {
                    printf("Database not created | updated yet. Cannot save\n");
                    break;
                }

                if (db_saved)
                {
                    printf("Database has already been saved\n");

                    char choice;
                    printf("Do you want to save again? (y/n): ");
                    while (1)
                    {
                        scanf(" %c", &choice); // Skip leading whitespace including newline

                        if (choice == 'y' || choice == 'Y')
                        {
                            printf("Proceeding to save again...\n");
                            break; 
                        }
                        else if (choice == 'n' || choice == 'N')
                        {
                            printf("Save operation canceled\n");
                            break; 
                        }
                        else
                        {
                            printf("Invalid choice. Please enter 'y' or 'n': ");
                        }
                    }
                     while (getchar() != '\n')
                        ;

                    if (choice == 'n' || choice == 'N')
                    {
                        break; // Exit the case, return to main menu
                    }
                }

                 // Load the last saved file
                load_last_saved_file(last_saved_file);
                printf("\nLast saved file: %s\n", last_saved_file);
                
                char filename[100];
                printf("Enter filename to save database [Press Enter to take default: %s]: ", last_saved_file);
                
                 
                
                if (fgets(filename, sizeof(filename), stdin) != NULL)
                {
                    
                    size_t len = strlen(filename);
                    if (len > 0 && filename[len - 1] == '\n')
                        filename[len - 1] = '\0';

                    if (strlen(filename) == 0)
                    {
                        
                        strcpy(filename, last_saved_file);
                        printf("\nProceeding with default file '%s'\n", filename);
                    }
                    else
                    {
                        printf("\nProceeding with file '%s'\n", filename);
                    }
                }

                printf("\nSaving database to '%s'\n", filename);
                if (save_Database(hash_table, filename) != SUCCESS)
                {
                    printf("\nSaving failed\n");
                    break;
                }

                strcpy(last_saved_file, filename);
                save_last_saved_file(last_saved_file); 
                db_saved = 1;

                printf("\nDatabase saved successfully\n");
                break;

            }
            case 6:
            {
                if (db_created)
                {
                    printf("Database already created. You can only add new files later (via Create Database option).\n");
                    break;
                }

                // Load last saved backup file
                load_last_saved_file(last_saved_file);
                printf("\nLast saved file: %s\n", last_saved_file);

                char filename[100];
                printf("Enter filename to update database from [Press Enter to take last saved file: %s]: ", last_saved_file);

                if (scanf("%99[^\n]", filename) != 1)
                {
                    strcpy(filename, last_saved_file); // use last saved file if Enter pressed
                }
                getchar(); // consume newline

                // Validate backup
                if (!validate_backup_file(filename))
                {
                    printf("Validation failed. Update operation aborted.\n");
                    break;
                }

                if (is_backup_used(filename))
                {
                    printf("Backup file '%s' was already used. Skipping update.\n", filename);
                    break;
                }

                printf("\nUpdating database from '%s'\n", filename);

                if (update_Database(hash_table, filename, &file_list) != SUCCESS)
                {
                    printf("Updating Database failed from %s\n", filename);
                    break;
                }

                printf("\nUpdated File List is:\n");
                print_file_list(file_list);

                if (file_list != NULL)
                {
                    printf("\nNew files detected. You can now create date base for new file\n");
                }
                else
                {
                    printf("\nNo new files found to update.\n");
                }

                mark_backup_used(filename);
                db_created = 0; // mark as not fully created yet (waiting for user to create)
                printf("\nDatabase update from '%s' completed successfully.\n", filename);
                break;
            }

           case 7:
           printf("Exiting program.\n");
           free_Database(hash_table, SIZE);
           free_FileList(file_list);
           return 0;

        default:
            printf("Invalid choice. Please select again.\n");
         
        }

    }





   

  
    

}