#ifndef BOOKS_H
#define BOOKS_H

typedef struct
{
    char isbn[20];
    char title[20];
    char author[20];
    int year;
    double price;
} Book;

Book *create_book(const char *isbn, const char *title, const char *author, const int year, const double price);

Book *search_by_isbn(const char *isbn);

int delete_book(Book *book);

int get_books_length();

Book **get_books();

void load_books_from_file(const char *file_name);
void save_books_in_file(const char *file_name);

#endif