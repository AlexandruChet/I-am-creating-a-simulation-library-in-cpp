#include "library.h"
#include <fstream>
#include <iostream>
#include <vector>
#include <sstream>

void readLibraryFromFile(
    const std::string& filename,
    std::vector<Book>& library)
{
    std::ifstream file(filename);

    if (!file.is_open())
    {
        std::cerr << "Cannot open file: " << filename << std::endl;
        return;
    }

    std::string line;

    while (std::getline(file, line))
    {
        std::stringstream ss(line);
        Book book;
        char comma;

        ss >> book.id >> comma;
        std::getline(ss, book.title, ',');
        std::getline(ss, book.author, ',');
        ss >> book.year >> comma;
        ss >> book.available;

        library.push_back(book);
    }
}

void show_find_book(const std::vector<Book> &library)
{
    std::string title;
    std::cout << "Write your book name: ";
    std::getline(std::cin >> std::ws, title);

    bool found = false;

    for (const Book &book : library)
    {
        if (book.title == title)
        {
            std::cout << "ID: " << book.id << '\n';
            std::cout << "Title: " << book.title << '\n';
            std::cout << "Author: " << book.author << '\n';
            std::cout << "Year: " << book.year << '\n';
            std::cout << "Available: "
                      << (book.available ? "Yes" : "No") << "\n\n";
            found = true;
        }
    }

    if (!found)
    {
        std::cout << "Book not found\n";
    }
}
