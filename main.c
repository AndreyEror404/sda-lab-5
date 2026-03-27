
#include "data.h"
#include <windows.h>

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    Catalog catalog;
    initCatalog(&catalog);

    int choice;
    char tempTitle[100];

    do {
        printf("1. Добавить книгу\n");
        printf("2. Показать каталог (Inorder)\n");
        printf("3. Показать каталог (Preorder)\n");
        printf("4. Показать каталог (Postorder)\n");
        printf("5. Показать каталог (BFS)\n");
        printf("6. Показать дерево (схематично)\n");
        printf("7. Поиск книги\n");
        printf("8. Удалить книгу по названию\n");
        printf("9. Найти минимум и максимум\n");
        printf("10. Высота дерева\n");
        printf("11. Сохранить в файл\n");
        printf("12. Загрузить из файла\n");
        printf("13. Очистить дерево\n");

        printf("0. Выйти\n");
        printf("Выберите действие: ");

        if (scanf("%d", &choice) != 1) {
            while (getchar() != '\n');
            continue;
        }
        getchar();

        switch (choice) {
            case 1:
                addBook(&catalog);
                break;

            case 2:
                inorderTraversal(catalog.root);
                break;

            case 3:
                preorderTraversal(catalog.root);
                break;

            case 4:
                postorderTraversal(catalog.root);
                break;

            case 5:
                bfsTraversal(catalog.root);
                break;

            case 6:
                showTree(catalog.root);
                break;

            case 7:
                searchBooks(&catalog);
                break;

            case 8: {
                printf("Введите точное название для удаления: ");
                fgets(tempTitle, 100, stdin);
                tempTitle[strcspn(tempTitle, "\n")] = 0;

                bool deleted = false;
                catalog.root = deleteBookRecursive(catalog.root, tempTitle, &deleted);

                if (deleted) {
                    catalog.size--;
                    printf("Книга успешно удалена.\n");
                } else {
                    printf("Книга не найдена.\n");
                }
                break;
            }

            case 9: {
                TreeNode* minN = findMin(catalog.root);
                TreeNode* maxN = findMax(catalog.root);

                if (minN)
                    printf("Минимум: %s\n", minN->data.title);
                if (maxN)
                    printf("Максимум: %s\n", maxN->data.title);
                if (!minN && !maxN)
                    printf("Дерево пустое.\n");
                break;
            }

            case 10:
                printf("Высота дерева: %d\n", getTreeHeight(catalog.root));
                break;

            case 11:
                saveCatalogToFile(&catalog, "books.txt");
                printf("Сохранено в books.txt\n");
                break;

            case 12:
                loadCatalogFromFile(&catalog, "books.txt");
                printf("Загружено из books.txt\n");
                break;

            case 13:
                freeTree(catalog.root);
                catalog.root = NULL;
                catalog.size = 0;
                printf("Дерево очищено.\n");
                break;

            case 0:
                printf("Выход из программы.\n");
                break;

            default:
                printf("Некорректный выбор.\n");
        }

    } while (choice != 0);

    freeTree(catalog.root);
    return 0;
}
