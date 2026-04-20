#pragma once
#include <iostream>
#include <string>
using std::string;
using std::cout;
using std::cin;
using std::endl;
using std::swap;
using std::to_string;

const short SIZE = 50;

struct Book
{
	char name[SIZE];
	char author[SIZE];
	char publisher[SIZE];
	char genre[SIZE];
};

void printBook(const Book& book, const string text = "");
void printBooks(const Book* library, const int& SIZE);
void editBook(Book& book);

int findByTitle(const Book* library, const int& size, const char* title);
int findByAuthor(const Book* library, const int& size, const char* author, const int& start = 0);

void sortByAuthor(Book* library, const int& size);
void sortByTitle(Book* library, const int& size);
void sortByPublisher(Book* library, const int& size);

int compareIgnoreCase(const char* a, const char* b);

void push(Book*& library, int& size, Book book);
void removeBook(Book*& library, int& size, int index);

void menu(Book*& library, int& size);