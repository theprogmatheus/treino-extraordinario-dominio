#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "books.h"

int length = 0;
int capacity = 1000;
Book *books[1000];

Book *create_book(const char *isbn, const char *title, const char *author, const int year, const double price)
{
    for (int i = 0; i < length; i++)
    {
        if (strcmp(books[i]->isbn, isbn) == 0)
            return NULL;
    }

    Book *book = malloc(sizeof(Book));
    strcpy(book->isbn, isbn);
    strcpy(book->title, title);
    strcpy(book->author, author);
    book->year = year;
    book->price = price;
    return books[length++] = book;
}

Book *search_by_isbn(const char *isbn)
{
    for (int i = 0; i < length; i++)
    {
        if (strcmp(books[i]->isbn, isbn) == 0)
            return books[i];
    }
    return NULL;
}

int delete_book(Book *book)
{
    int index = -1;
    for (int i = 0; i < length; i++)
    {
        if (book == books[i])
        {
            index = i;
            break;
        }
    }
    if (index != -1)
    {
        free(book);
        for (int i = index; i < length - 1; i++)
        {
            books[i] = books[i + 1];
        }
        length--;
        return 1;
    }
    return 0;
}

int get_books_length()
{
    return length;
}

Book **get_books()
{
    return books;
}

void save_books_in_file(const char *file_name)
{
    FILE *f = fopen(file_name, "wb");
    if (f == NULL)
    {
        printf("Unable to save books in file.\n");
        return;
    }
    fwrite(&length, sizeof(int), 1, f);
    for (int i = 0; i < length; i++)
    {
        fwrite(books[i], sizeof(Book), 1, f);
    }
    fclose(f);
}

void load_books_from_file(const char *file_name)
{
    FILE *f = fopen(file_name, "rb");
    if (f == NULL)
    {
        printf("Unable to load books from file.\n");
        return;
    }

    fread(&length, sizeof(int), 1, f);
    for (int i = 0; i < length; i++)
    {
        Book *book = malloc(sizeof(Book));
        fread(book, sizeof(Book), 1, f);
        books[i] = book;
    }
    fclose(f);
}
