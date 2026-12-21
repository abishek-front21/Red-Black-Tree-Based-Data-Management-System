#include <stdio.h>
#include "red_black_tree.h"

static void print_menu(void)
{
    printf("\n========== RED BLACK TREE ==========\n");
    printf("1. Create a tree / Insert elements\n");
    printf("2. Display\n");
    printf("3. Search a node\n");
    printf("4. Find Maximum node in Tree\n");
    printf("5. Find Minimum node in Tree\n");
    printf("6. Delete a node\n");
    printf("7. Delete Minimum node\n");
    printf("8. Delete Maximum node\n");
    printf("9. Exit\n");
    printf("Enter your choice: ");
}

int main(void)
{
    tree_t *root;
    int choice;
    int value;
    int result;
    char again;
    data_t answer;

    initialize_tree(&root);

    while (1)
    {
        print_menu();

        if (scanf("%d", &choice) != 1)
        {
            printf("\nInvalid input. Please enter a number.\n");
            break;
        }

        switch (choice)
        {
            case 1:
                do
                {
                    printf("Enter the element to insert: ");
                    if (scanf("%d", &value) != 1)
                    {
                        printf("Invalid input.\n");
                        destroy_tree(&root);
                        return 1;
                    }

                    result = insert(&root, value);
                    if (result == SUCCESS)
                        printf("%d inserted successfully.\n", value);
                    else
                        printf("Insertion failed. Value may already exist or memory allocation failed.\n");

                    printf("Do you want to insert another element? (y/n): ");
                    scanf(" %c", &again);
                } while (again == 'y' || again == 'Y');
                break;

            case 2:
                display_tree(root);
                break;

            case 3:
                printf("Enter the element to search: ");
                if (scanf("%d", &value) != 1)
                    goto invalid_input;
                if (search(root, value))
                    printf("%d found in the Red Black Tree.\n", value);
                else
                    printf("%d not found in the Red Black Tree.\n", value);
                break;

            case 4:
                if (find_maximum(&root, &answer))
                    printf("Maximum node in the tree is: %d\n", answer);
                else
                    printf("Tree is empty. Maximum does not exist.\n");
                break;

            case 5:
                if (find_minimum(&root, &answer))
                    printf("Minimum node in the tree is: %d\n", answer);
                else
                    printf("Tree is empty. Minimum does not exist.\n");
                break;

            case 6:
                printf("Enter the element to delete: ");
                if (scanf("%d", &value) != 1)
                    goto invalid_input;
                if (delete(&root, value))
                    printf("%d deleted successfully.\n", value);
                else
                    printf("%d not found. Nothing was deleted.\n", value);
                break;

            case 7:
                if (delete_minimum(&root))
                    printf("Minimum node deleted successfully.\n");
                else
                    printf("Tree is empty. Nothing to delete.\n");
                break;

            case 8:
                if (delete_maximum(&root))
                    printf("Maximum node deleted successfully.\n");
                else
                    printf("Tree is empty. Nothing to delete.\n");
                break;

            case 9:
                destroy_tree(&root);
                printf("Exiting program. Memory released.\n");
                return 0;

            default:
                printf("Invalid choice. Please select 1 to 9.\n");
                break;
        }
    }

    destroy_tree(&root);
    return 1;

invalid_input:
    printf("Invalid input. Please run the program again.\n");
    destroy_tree(&root);
    return 1;
}
