#include "library_book.h"

void printBook(const Book& book, const string text)
{
	if (!text.empty())
		cout << "\n=================== " << text << " ===================" << endl;
	cout << "\t\t Title :: " << book.name << endl;
	cout << "\t\t Author :: " << book.author << endl;
	cout << "\t\t Publisher :: " << book.publisher << endl;
	cout << "\t\t Genre :: " << book.genre << endl;
}

void printBooks(const Book* library, const int& size)
{
	for (size_t i = 0; i < size; i++)
	{
		printBook(library[i], "Book #" + to_string(i + 1));
	}
}

void editBook(Book& book)
{
	cout << "\t\t Etnret title :: "; cin.getline(book.name, SIZE);
	cout << "\t\t Etnret Author :: "; cin.getline(book.author, SIZE);
	cout << "\t\t Etnret Publisher :: "; cin.getline(book.publisher, SIZE);
	cout << "\t\t Etnret Genre :: "; cin.getline(book.genre, SIZE);
}

int findByTitle(const Book* library, const int& size, const char* title)
{
	for (int i = 0; i < size; i++)
	{
		if (compareIgnoreCase(library[i].name, title) == 0)
			return i;
	}
	return -1;
}

int findByAuthor(const Book* library, const int& size, const char* author, const int& start)
{
	for (size_t i = start; i < size; i++)
	{
		if (compareIgnoreCase(library[i].author, author) == 0)
			return i;
	}
	return -1;
}



int compareIgnoreCase(const char* a, const char* b)
{
	while (*a && *b)
	{
		char ca = tolower(*a);
		char cb = tolower(*b);

		if (ca != cb)
			return ca - cb;

		a++;
		b++;
	}
	return *a - *b;
}

void sortByAuthor(Book* library, const int& size)
{
	for (int i = 0; i < size - 1; i++)
	{
		for (int j = 0; j < size - i - 1; j++)
		{
			if (compareIgnoreCase(library[j].author, library[j + 1].author) > 0)
			{
				std::swap(library[j], library[j + 1]);
			}
		}
	}
}

void sortByTitle(Book* library, const int& size)
{
	for (size_t i = 0; i < size - 1; i++)
	{
		for (size_t j = 0; j < size - i - 1; j++)
		{
			if (compareIgnoreCase(library[j].name, library[j + 1].name) > 0)
			{
				swap(library[j], library[j + 1]);
			}
		}
	}
}

void sortByPublisher(Book* library, const int& size)
{
	for (int i = 0; i < size - 1; i++)
	{
		for (int j = 0; j < size - i - 1; j++)
		{
			if (compareIgnoreCase(library[j].publisher, library[j + 1].publisher) > 0)
			{
				std::swap(library[j], library[j + 1]);
			}
		}
	}
}

void push(Book*& library, int& size, Book book)
{
	auto tmp = new Book[size + 1];
	for (size_t i = 0; i < size; i++)
	{
		tmp[i] = library[i];
	}
	tmp[size++] = book;
	delete[]library;
	library = tmp;
}

void removeBook(Book*& library, int& size, int index)
{
	if (index < 0 || index >= size) return;

	Book* tmp = new Book[size - 1];

	for (int i = 0; i < size; i++)
	{
		if (i < index)
			tmp[i] = library[i];
		else if (i > index)
			tmp[i - 1] = library[i];
	}

	size--;

	delete[] library;
	library = tmp;
}

void menu(Book*& library, int& size)
{
	int choice;

	do
	{
		cout << "\n===== MENU =====\n";
		cout << "1. Show books\n";
		cout << "2. Edit book\n";
		cout << "3. Find by author\n";
		cout << "4. Find by title\n";
		cout << "5. Sort by title\n";
		cout << "6. Sort by author\n";
		cout << "7. Sort by publisher\n";
		cout << "8. Add book\n";
		cout << "9. Remove by title\n";
		cout << "0. Exit\n";

		cin >> choice;
		cin.ignore();

		if (choice == 1)
		{
			printBooks(library, size);
		}

		else if (choice == 2)
		{
			int index;
			cout << "Enter index: ";
			cin >> index;
			cin.ignore();

			if (index >= 0 && index < size)
				editBook(library[index]);
		}

		else if (choice == 3)
		{
			char author[SIZE];
			cin.ignore(1000, '\n');

			cout << "Enter author: ";
			cin.getline(author, SIZE);
		}

		else if (choice == 4)
		{
			char title[SIZE];
			cin.ignore(1000, '\n');

			cout << "Enter title: ";
			cin.getline(title, SIZE);
		}

		else if (choice == 5)
			sortByTitle(library, size);

		else if (choice == 6)
			sortByAuthor(library, size);

		else if (choice == 7)
			sortByPublisher(library, size);

		else if (choice == 8)
		{
			Book book;
			editBook(book);
			push(library, size, book);
		}

		else if (choice == 9)
		{
			char title[SIZE];

			cout << "\nEnter title to delete: ";
			cin.getline(title, SIZE);

			int index = findByTitle(library, size, title);

			if (index != -1)
			{
				removeBook(library, size, index);
				cout << "===Book deleted!===\n";
			}
			else
			{
				cout << "===Book not found!===\n";
			}
		}

	} while (choice != 0);
}
