#ifndef DATA_H
#define DATA_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <windows.h>

// Структура для описания книги
typedef struct {
    char title[100];
    char author[100];
    int year;
    char genre[50];
    int pages;
} Book;

// Узел бинарного дерева
typedef struct TreeNode {
    Book data;
    struct TreeNode* left;
    struct TreeNode* right;
} TreeNode;

// Каталог книг на основе BST
typedef struct {
    TreeNode* root;
    int size;
} Catalog;

// Прототипы функций
void initCatalog(Catalog* catalog);
TreeNode* createNode(Book book);
void insertBook(Catalog* catalog, Book book);
void preorderTraversal(TreeNode* root);
void inorderTraversal(TreeNode* root);
void postorderTraversal(TreeNode* root);
void bfsTraversal(TreeNode* root);
TreeNode* searchBook(TreeNode* root, const char* title);
void clearTree(TreeNode* root);
void addBook(Catalog* catalog);
void editBook(Catalog* catalog);
void searchBooks(Catalog* catalog);
void showTree(TreeNode* root);


// Новые функции
TreeNode* deleteBookRecursive(TreeNode* root, const char* title, bool* deleted);
TreeNode* findMin(TreeNode* node);
TreeNode* findMax(TreeNode* node);
int getTreeHeight(TreeNode* node);
void saveCatalogToFile(Catalog* catalog, const char* filename);
void loadCatalogFromFile(Catalog* catalog, const char* filename);
void saveTreeToFile(TreeNode* node, FILE* file);
void freeTree(TreeNode* node);

#endif // DATA_H
