#include "data.h"
#include <windows.h>

#include "data.h"

// Инициализация каталога
void initCatalog(Catalog* catalog) {
    catalog->root = NULL; // дерево пустое
    catalog->size = 0;    // количество книг = 0
}

// Создание нового узла дерева
TreeNode* createNode(Book book) {
    TreeNode* newNode = (TreeNode*)malloc(sizeof(TreeNode)); // выделяем память
    newNode->data = book;   // записываем данные книги
    newNode->left = NULL;   // левый потомок отсутствует
    newNode->right = NULL;  // правый потомок отсутствует
    return newNode;
}

// Вставка книги в BST (рекурсивно)
TreeNode* insertBookRecursive(TreeNode* root, Book book) {

    // БАЗОВЫЙ СЛУЧАЙ РЕКУРСИИ:
    // если дошли до пустого места , то создаем новый узел
    if (root == NULL) {
        return createNode(book);
    }

    // сравниваем названия книг
    int cmp = strcmp(book.title, root->data.title);

    if (cmp < 0) {
        // если новая книга "меньше" , то идем в левое поддерево
        // РЕКУРСИЯ: вызываем ту же функцию для левого поддерева
        root->left = insertBookRecursive(root->left, book);
    } else if (cmp > 0) {
        // если больше , то идем в правое поддерево
        // РЕКУРСИЯ: вызываем ту же функцию для правого поддерева
        root->right = insertBookRecursive(root->right, book);
    }

    // возвращаем текущий узел (важно для связывания дерева)
    return root;
}

// Вставка книги в каталог (обертка)
void insertBook(Catalog* catalog, Book book) {
    catalog->root = insertBookRecursive(catalog->root, book);
    catalog->size++;
}


// Добавление книги (ввод с клавиатуры)
void addBook(Catalog* catalog) {
    Book newBook;

    printf("Введите название книги: ");
    fgets(newBook.title, sizeof(newBook.title), stdin);
    newBook.title[strcspn(newBook.title, "\n")] = '\0';

    printf("Введите автора книги: ");
    fgets(newBook.author, sizeof(newBook.author), stdin);
    newBook.author[strcspn(newBook.author, "\n")] = '\0';

    printf("Введите год издания: ");
    scanf("%d", &newBook.year);
    getchar();

    printf("Введите жанр книги: ");
    fgets(newBook.genre, sizeof(newBook.genre), stdin);
    newBook.genre[strcspn(newBook.genre, "\n")] = '\0';

    printf("Введите количество страниц: ");
    scanf("%d", &newBook.pages);
    getchar();

    insertBook(catalog, newBook);
    printf("Книга добавлена в каталог!\n");
}


// ---------------- ОБХОДЫ ДЕРЕВА ----------------

// Прямой обход (NLR: Node → Left → Right)
void preorderTraversal(TreeNode* root) {
    if (root == NULL) return; // базовый случай

    // сначала обрабатываем текущий узел
    printf("%s | %s | %d | %s | %d страниц\n",
           root->data.title,
           root->data.author,
           root->data.year,
           root->data.genre,
           root->data.pages);

    // РЕКУРСИЯ: идем влево
    preorderTraversal(root->left);

    // РЕКУРСИЯ: идем вправо
    preorderTraversal(root->right);
}

// Центрированный обход (LNR: Left → Node → Right)
// дает отсортированный список (для BST)
void inorderTraversal(TreeNode* root) {
    if (root == NULL) return;

    // РЕКУРСИЯ: сначала левое поддерево
    inorderTraversal(root->left);

    // затем текущий узел
    printf("%s | %s | %d | %s | %d страниц\n",
           root->data.title,
           root->data.author,
           root->data.year,
           root->data.genre,
           root->data.pages);

    // РЕКУРСИЯ: потом правое поддерево
    inorderTraversal(root->right);
}

// Обратный обход (LRN: Left → Right → Node)
void postorderTraversal(TreeNode* root) {
    if (root == NULL) return;

    // РЕКУРСИЯ: левое поддерево
    postorderTraversal(root->left);

    // РЕКУРСИЯ: правое поддерево
    postorderTraversal(root->right);

    // в конце обрабатываем текущий узел
    printf("%s | %s | %d | %s | %d страниц\n",
           root->data.title,
           root->data.author,
           root->data.year,
           root->data.genre,
           root->data.pages);
}


// Обход в ширину (BFS без рекурсии)
void bfsTraversal(TreeNode* root) {
    if (root == NULL) return;

    TreeNode* queue[100]; // очередь
    int front = 0, rear = 0;

    queue[rear++] = root;

    while (front < rear) {
        TreeNode* current = queue[front++];

        printf("%s | %s | %d | %s | %d страниц\n",
               current->data.title,
               current->data.author,
               current->data.year,
               current->data.genre,
               current->data.pages);

        if (current->left != NULL) queue[rear++] = current->left;
        if (current->right != NULL) queue[rear++] = current->right;
    }
}


// Поиск книги (рекурсивный)
TreeNode* searchBook(TreeNode* root, const char* title) {

    // БАЗОВЫЙ СЛУЧАЙ:
    // либо не нашли (NULL), либо нашли совпадение
    if (root == NULL || strcmp(root->data.title, title) == 0) {
        return root;
    }

    if (strcmp(title, root->data.title) < 0) {
        // РЕКУРСИЯ: ищем в левом поддереве
        return searchBook(root->left, title);
    } else {
        // РЕКУРСИЯ: ищем в правом поддереве
        return searchBook(root->right, title);
    }
}

// Очистка дерева (рекурсивно освобождаем память)
void clearTree(TreeNode* root) {
    if (root == NULL) return;

    // РЕКУРСИЯ: сначала удаляем потомков
    clearTree(root->left);
    clearTree(root->right);

    // затем удаляем текущий узел
    free(root);
}


// Поиск книг (обертка)
void searchBooks(Catalog* catalog) {
    char title[100];

    printf("Введите название книги для поиска: ");
    fgets(title, sizeof(title), stdin);
    title[strcspn(title, "\n")] = '\0';

    TreeNode* result = searchBook(catalog->root, title);

    if (result != NULL) {
        printf("\n--- Книга найдена ---\n");
        printf("Название: %s\n", result->data.title);
        printf("Автор: %s\n", result->data.author);
        printf("Год издания: %d\n", result->data.year);
        printf("Жанр: %s\n", result->data.genre);
        printf("Количество страниц: %d\n", result->data.pages);
    } else {
        printf("Книга не найдена.\n");
    }
}


// Вспомогательная функция для печати дерева (рекурсивная)
void printTree(TreeNode* root, int space) {
    if (root == NULL) return;

    space += 5; // увеличиваем отступ

    // РЕКУРСИЯ: сначала печатаем правое поддерево
    printTree(root->right, space);

    printf("\n");
    for (int i = 5; i < space; i++) {
        printf(" ");
    }

    // печатаем текущий узел
    printf("%s\n", root->data.title);

    // РЕКУРСИЯ: затем левое поддерево
    printTree(root->left, space);
}

// Обертка
void showTree(TreeNode* root) {
    printf("\n--- Структура дерева ---\n");
    printTree(root, 0);
    printf("\n");
}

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
