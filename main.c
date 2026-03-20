#include "data.h"
#include <windows.h>

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    Catalog catalog;
    initCatalog(&catalog);

    int choice;
    do {
        printf("\n--- Меню ---\n");
        printf("1. Добавить книгу\n");
        printf("2. Показать каталог (Inorder)\n");
        printf("3. Показать каталог (Preorder)\n");
        printf("4. Показать каталог (Postorder)\n");
        printf("5. Показать каталог (BFS)\n");
        printf("6. Показать дерево\n");
        printf("7. Поиск книги\n");
        printf("8. Выйти\n");
        printf("Выберите действие: ");
        scanf("%d", &choice);
        getchar();

        switch (choice) {
            case 1: addBook(&catalog); break;
            case 2: inorderTraversal(catalog.root); break;
            case 3: preorderTraversal(catalog.root); break;
            case 4: postorderTraversal(catalog.root); break;
            case 5: bfsTraversal(catalog.root); break;
            case 6: showTree(catalog.root); break;
            case 7: searchBooks(&catalog); break;
            case 8: printf("Выход из программы.\n"); break;
            default: printf("Некорректный выбор.\n");
        }
    } while (choice != 8);

    clearTree(catalog.root);
    return 0;
}
