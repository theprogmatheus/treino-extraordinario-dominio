#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "books.h"

#define DB_FILE_NAME "LIVROS.DAT"

void createBook()
{
    char isbn[20];
    char title[20];
    char author[20];
    int year;
    double price;

    scanf("%*c");

    printf("Informe o ISBN:\n");
    fgets(isbn, 20, stdin);
    isbn[strcspn(isbn, "\n")] = '\0';

    printf("Informe o titulo:\n");
    fgets(title, 20, stdin);
    title[strcspn(title, "\n")] = '\0';

    printf("Informe o autor:\n");
    fgets(author, 20, stdin);
    author[strcspn(author, "\n")] = '\0';

    printf("Informe o ano:\n");
    scanf("%d", &year);

    printf("Informe o preco:\n");
    scanf("%lf", &price);

    Book *book = create_book(isbn, title, author, year, price);

    if (book == NULL)
    {
        printf("Ja existe um livro com esse ISBN.\n");
    }
    else
    {
        printf("Livro cadastrado com sucesso.\n");
    }
}

void showBooks()
{
    Book **books = get_books();
    int length = get_books_length();
    for (int i = 0; i < length; i++)
    {
        if (i != 0)
            printf("=========================\n\n");
        Book *book = books[i];

        printf("ISBN: %s\n", book->isbn);
        printf("Titulo: %s\n", book->title);
        printf("Autor: %s\n", book->author);
        printf("Ano: %d, Preco: %.2f\n\n", book->year, book->price);
    }
}

void searchBookByISBN()
{
    char isbn[20];
    scanf("%*c");
    printf("Informe o ISBN:\n");
    fgets(isbn, 20, stdin);
    isbn[strcspn(isbn, "\n")] = '\0';

    Book *book = search_by_isbn(isbn);

    if (book == NULL)
    {
        printf("Livro nao encontrado.\n");
    }
    else
    {
        printf("\nISBN: %s\n", book->isbn);
        printf("Titulo: %s\n", book->title);
        printf("Autor: %s\n", book->author);
        printf("Ano: %d, Preço: %.2f\n\n", book->year, book->price);
    }
}

void deleteBook()
{
    char isbn[20];
    scanf("%*c");
    printf("Informe o ISBN:\n");
    fgets(isbn, 20, stdin);
    isbn[strcspn(isbn, "\n")] = '\0';

    Book *book = search_by_isbn(isbn);

    if (book == NULL)
    {
        printf("Livro nao encontrado.\n");
    }
    else
    {
        printf("\nISBN: %s\n", book->isbn);
        printf("Titulo: %s\n", book->title);
        printf("Autor: %s\n", book->author);
        printf("Ano: %d, Preço: %.2f\n\n", book->year, book->price);

        printf("Voce tem certeza que deseja deletar esse livro? (s/N): ");
        char confirmation;
        scanf("%c", &confirmation);

        if (confirmation == 's' || confirmation == 'S')
        {
            if (delete_book(book))
            {
                printf("Livro deletado com sucesso.\n");
            }
            else
            {
                printf("Nao foi possivel deletar o livro.\n");
            }
        }
        else
        {
            printf("Operacao cancelada.\n");
        }
    }
}

void saveDBFile()
{
    save_books_in_file(DB_FILE_NAME);
}

void loadFromDBFile()
{
    load_books_from_file(DB_FILE_NAME);
}

void freeMemory()
{
    Book **books = get_books();
    int length = get_books_length();
    for (int i = 0; i < length; i++)
    {
        Book *book = books[i];
        free(book);
    }
}

void handleMenu(int *op)
{
    printf("==================\n");
    printf("1 - Cadastrar livro\n");
    printf("2 - Listar livros\n");
    printf("3 - Buscar livro por ISBN\n");
    printf("4 - Remover livro\n");
    printf("5 - Salvar no arquivo\n");
    printf("6 - Carregar do arquivo\n");
    printf("0 - Sair\n");
    printf("==================\n");
    scanf("%d", op);

    switch (*op)
    {
    case 0:
        printf("Bye.");
        freeMemory();
        break;
    case 1:
        createBook();
        break;
    case 2:
        showBooks();
        break;
    case 3:
        searchBookByISBN();
        break;
    case 4:
        deleteBook();
        break;
    case 5:
        saveDBFile();
        break;
    case 6:
        loadFromDBFile();
        break;
    default:
        break;
    }
}

int main()
{
    int op;
    do
    {
        handleMenu(&op);
    } while (op != 0);

    return 0;
}