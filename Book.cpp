/********************************************************************
** File:     Book.cpp
** Project:  CMSC 202 Project 2, Fall 2024
** Author:   Christian Wilkins
** Date:     10/10/2024
** Section:  11
** E-mail:   cwilkin2@umbc.edu
**
** The file contains the function definitions for the Book class
** member functions. It constructs the Book and then both sets and
** gets the year, title, author, and score. It also contains the
** member function DisplayBook to display its member variables.
**
**
********************************************************************/


#include "Book.h"
#include "Library.h"


// Book - Default Constructor
// Constructor to make Book
Book::Book()
{
} 


// Book - Overloaded constructor
// Constructor to make book given the year, title, author, and score
Book::Book(int year, string title, string author, double score)
{
}


// GetYear
// Returns the Book's year published
int Book::GetYear()
{
  return m_year;
}


// GetTitle
// Returns the Book's title
string Book::GetTitle()
{
  return m_title;
}


// Get Author
// Returns the Book's author
string Book::GetAuthor()
{
  return m_author;
}


// GetScore
// Returns the Book's score
double Book::GetScore()
{
  return m_score;
}


// SetYear
// Sets the year to the given year
void Book::SetYear(int year)
{
  m_year = year;
}


// SetTitle
// Sets the title to the given title
void Book::SetTitle(string title)
{
  m_title = title;
}


// SetAuthor
// Sets m_author to the given author
void Book::SetAuthor(string author)
{
  m_author = author;
}


// SetScore
// Sets m_score to the given score
void Book::SetScore(double score)
{
  m_score = score;
}


// DisplayBook
// Displays the member variables of the Book
void Book::DisplayBook()
{
  // Index is printed by Library.cpp
  // This prints the member variables formatted specifically
  cout <<". "<<m_title<<" ("<<m_year<<") by ";
  cout <<m_author<<" with a score of "<<m_score<< endl;
}

