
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

    // БАЗОВЫЙ СЛУЧАЙ: если место пустое — создаем узел
    if (root == NULL) {
        return createNode(book);
    }

    // сравнение названий книг
    int cmp = strcmp(book.title, root->data.title);

    if (cmp < 0) {
        // РЕКУРСИЯ: идем в левое поддерево
        root->left = insertBookRecursive(root->left, book);
    } else if (cmp > 0) {
        // РЕКУРСИЯ: идем в правое поддерево
        root->right = insertBookRecursive(root->right, book);
    }

    return root;
}

// Обертка
void insertBook(Catalog* catalog, Book book) {
    catalog->root = insertBookRecursive(catalog->root, book);
    catalog->size++;
}


// Добавление книги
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


// Прямой обход (NLR)
void preorderTraversal(TreeNode* root) {
    if (root == NULL) return;

    // сначала текущий узел
    printf("%s | %s | %d | %s | %d страниц\n",
           root->data.title,
           root->data.author,
           root->data.year,
           root->data.genre,
           root->data.pages);

    // РЕКУРСИЯ: левое и правое поддерево
    preorderTraversal(root->left);
    preorderTraversal(root->right);
}

// Центрированный обход (LNR)
void inorderTraversal(TreeNode* root) {
    if (root == NULL) return;

    // левое поддерево
    inorderTraversal(root->left);

    // текущий узел
    printf("%s | %s | %d | %s | %d страниц\n",
           root->data.title,
           root->data.author,
           root->data.year,
           root->data.genre,
           root->data.pages);

    // правое поддерево
    inorderTraversal(root->right);
}

// Обратный обход (LRN)
void postorderTraversal(TreeNode* root) {
    if (root == NULL) return;

    postorderTraversal(root->left);
    postorderTraversal(root->right);

    printf("%s | %s | %d | %s | %d страниц\n",
           root->data.title,
           root->data.author,
           root->data.year,
           root->data.genre,
           root->data.pages);
}

// Обход в ширину (BFS)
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

        if (current->left) queue[rear++] = current->left;
        if (current->right) queue[rear++] = current->right;
    }
}


// Рекурсивный поиск
TreeNode* searchBook(TreeNode* root, const char* title) {

    // базовый случай
    if (root == NULL || strcmp(root->data.title, title) == 0)
        return root;

    if (strcmp(title, root->data.title) < 0)
        return searchBook(root->left, title);
    else
        return searchBook(root->right, title);
}

// Обертка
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
        printf("Год: %d\n", result->data.year);
        printf("Жанр: %s\n", result->data.genre);
        printf("Страниц: %d\n", result->data.pages);
    } else {
        printf("Книга не найдена.\n");
    }
}


// Печать структуры дерева
void printTree(TreeNode* root, int space) {
    if (root == NULL) return;

    space += 5;

    // сначала правое поддерево
    printTree(root->right, space);

    printf("\n");
    for (int i = 5; i < space; i++) printf(" ");

    printf("%s\n", root->data.title);

    // затем левое
    printTree(root->left, space);
}

// Обертка
void showTree(TreeNode* root) {
    printf("\n--- Структура дерева ---\n");
    printTree(root, 0);
    printf("\n");
}


// Поиск минимального элемента в дереве (самый левый узел)
// Идея: в бинарном дереве поиска все меньшие значения находятся слева,
// поэтому идем по левым указателям до конца
TreeNode* findMin(TreeNode* node) {
    while (node && node->left != NULL)
        node = node->left; // двигаемся влево, пока есть потомок
    return node; // возвращаем самый левый узел
}

// Поиск максимального элемента (самый правый узел)
// Аналогично минимуму, но идем вправо, т.к. там находятся большие значения
TreeNode* findMax(TreeNode* node) {
    while (node && node->right != NULL)
        node = node->right; // двигаемся вправо до конца
    return node; // возвращаем самый правый узел
}

// Вычисление высоты дерева
// Высота = максимальная глубина (количество уровней)
int getTreeHeight(TreeNode* node) {
    if (node == NULL) return 0; // пустое дерево имеет высоту 0

    // рекурсивно находим высоту левого и правого поддеревьев
    int left = getTreeHeight(node->left);
    int right = getTreeHeight(node->right);

    // берем максимальную из двух и добавляем 1 (текущий уровень)
    return (left > right ? left : right) + 1;
}

// Рекурсивное удаление узла из бинарного дерева поиска
// Рассматриваются 3 случая: лист, один ребенок, два ребенка
TreeNode* deleteBookRecursive(TreeNode* root, const char* title, bool* deleted) {
    if (root == NULL) return NULL; // если дерево пустое или элемент не найден

    // сравниваем название книги с текущим узлом
    int cmp = strcmp(title, root->data.title);

    if (cmp < 0)
        // если искомый элемент меньше — идем в левое поддерево
        root->left = deleteBookRecursive(root->left, title, deleted);
    else if (cmp > 0)
        // если больше — идем в правое поддерево
        root->right = deleteBookRecursive(root->right, title, deleted);
    else {
        // нашли узел, который нужно удалить
        *deleted = true;

        // СЛУЧАЙ 1 и 2: нет детей или есть только один ребенок
        if (root->left == NULL) {
            TreeNode* temp = root->right; // сохраняем правого ребенка
            free(root); // удаляем текущий узел
            return temp; // возвращаем ребенка на место удаленного
        }
        else if (root->right == NULL) {
            TreeNode* temp = root->left; // сохраняем левого ребенка
            free(root);
            return temp;
        }

        // СЛУЧАЙ 3: два ребенка
        // находим минимальный элемент в правом поддереве (замену)
        TreeNode* temp = findMin(root->right);

        // копируем данные найденного узла в текущий
        root->data = temp->data;

        // удаляем дубликат из правого поддерева
        root->right = deleteBookRecursive(root->right, temp->data.title, deleted);
    }
    return root; // возвращаем (возможно обновленный) корень
}

// Очистка дерева
void clearTree(TreeNode* root) {
    if (root == NULL) return;

    clearTree(root->left);
    clearTree(root->right);
    free(root);
}

// Полное освобождение памяти
void freeTree(TreeNode* root) {
    clearTree(root);
}


// Сохранение дерева (рекурсивно)
void saveTreeToFile(TreeNode* node, FILE* file) {
    if (node == NULL) return;

    fprintf(file, "%s|%s|%d|%s|%d\n",
        node->data.title,
        node->data.author,
        node->data.year,
        node->data.genre,
        node->data.pages);

    saveTreeToFile(node->left, file);
    saveTreeToFile(node->right, file);
}

// Сохранение каталога
void saveCatalogToFile(Catalog* catalog, const char* filename) {
    FILE* file = fopen(filename, "w");

    if (file == NULL) {
        printf("Ошибка открытия файла!\n");
        return;
    }

    saveTreeToFile(catalog->root, file);
    fclose(file);
}

// Загрузка каталога
void loadCatalogFromFile(Catalog* catalog, const char* filename) {
    FILE* file = fopen(filename, "r");

    if (file == NULL) {
        printf("Файл не найден.\n");
        return;
    }

    // очищаем старое дерево
    freeTree(catalog->root);
    catalog->root = NULL;
    catalog->size = 0;

    char line[512];

    while (fgets(line, sizeof(line), file)) {
        Book temp;

        if (sscanf(line, "%[^|]|%[^|]|%d|%[^|]|%d",
            temp.title, temp.author, &temp.year,
            temp.genre, &temp.pages) == 5) {

            insertBook(catalog, temp);
        }
    }

    fclose(file);
    printf("Загружено книг: %d\n", catalog->size);
}
