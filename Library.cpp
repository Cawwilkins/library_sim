/********************************************************************
** File:     Library.cpp
** Project:  CMSC 202 Project 2, Fall 2024
** Author:   Christian Wilkins
** Date:     10/10/2024
** Section:  11
** E-mail:   cwilkin2@umbc.edu
**
** The file contains the function definitions for the Library class
** member functions. It constructs the Library, creates the book
** catelog and waitlist, displays the main menu, displays the books,
** searches the catelog and waitlist, adds books to the waitlist,
** confirms if books exist in the waitlist, and displays the waitlist.
**
**
********************************************************************/


#include "Library.h"
#include "Book.h"


// Library - Default Constructor
// Default constructor to make new Library
Library::Library()
{
}


// Library - Overloaded Constructor
// Creates new Library and sends file to LoadCatalog to populate m_bookCatelog
Library::Library(string filename)
{
  // Load library
  Library::LoadCatalog(filename);

  // Initialize curent waitlist count to 0
  m_waitCount = 0;
  
  cout << "Catalog populated with " << NUM_BOOKS << " books." << endl;
}


// LoadCatalog
// Loads the provided file into the m_bookCatalog 
void Library::LoadCatalog(string filename)
{
  const int YEAR = 0;       // Index of year data point
  const int TITLE = 1;      // Index of title data point
  const int AUTHOR = 2;     // Index of author data point

  string temp;              // Temporary variable for getline
  string temp2;             // Second temporary variable for nested getline
  ifstream libraryFile;     // To later open the file
  int bookIncr = 0;         // To inrement the current book index
  int dataIncr = 0;         // To increment the current datapoint

  
  // Loading the file
  libraryFile.open(filename);
  while (getline(libraryFile, temp, DELIMETER))
  {
    
    // Checks if the first datapoint (year) will be loaded on this increment
    if (dataIncr == YEAR)
    {
      m_bookCatalog[bookIncr].SetYear(stoi(temp));
      dataIncr++;
    }
    
    // Checks if if second datapoint (title) will be loaded on this increment
    else if (dataIncr == TITLE)
    {
      m_bookCatalog[bookIncr].SetTitle(temp);
      dataIncr++;
    }

    // Checks if third datapoint (author) will be loaded on this increment
    else if (dataIncr == AUTHOR)
    {
      m_bookCatalog[bookIncr].SetAuthor(temp);

      // Fourth datapoint(score) has a different delimiter and needs to be
      // Loaded immediately after the third datapoint
      getline(libraryFile, temp2, '\n');
      m_bookCatalog[bookIncr].SetScore(stod(temp2));
      // Reset the data increment
      dataIncr = 0;
      // Move to next book
      bookIncr++;
    }
  }
  
  libraryFile.close();
}   


// MainMenu
// Main loop that controls the application and displays menu
void Library::MainMenu()
{
  const int OPTION_ONE = 1;        // First menu option (display books)
  const int OPTION_TWO = 2;        // Second menu option (search catelog)
  const int OPTION_THREE = 3;      // Third menu option (add book to waitlist)
  const int OPTION_FOUR = 4;       // Fourth menu option (display waitlist)
  const int QUIT = 5;              // Fifth menu optin (quit)

  int userChoice = 0;              // User's menu option

  // Displays available menu options and intakes user's menu choice
  while (userChoice != QUIT)
  {
    cout << "What would you like to do?" << endl;
    cout << "1. Display All Books" << endl;
    cout << "2. Search Catalog for Book Title" << endl;
    cout << "3. Add Book to Waitlist" << endl;
    cout << "4. Display Waitlist" << endl;
    cout << "5. Quit" << endl;
    cin >> userChoice;

    // Input validation
    if (userChoice < OPTION_ONE || userChoice > QUIT)
    {
      cout << "Invalid number" << endl;
    }

    // Executes corresponding action for user's menu choice
    if (userChoice == OPTION_ONE)
    {
      Library::DisplayBooks();
    }
    else if (userChoice == OPTION_TWO)
    {
      Library::SearchCatalog();
    }
    else if (userChoice == OPTION_THREE)
    {
      Library::AddBook();
    }
    else if (userChoice == OPTION_FOUR)
    {
      Library::DisplayWaitList();
    }
    
  }

  // To display once user chooses to quit
  cout << "Thank you for using the UMBC Library"<< endl;
}


// DisplayBooks
// Displays contents of Library catelog
void Library::DisplayBooks()
{
  const string QUIT_LOOP = "Q";    // Uppercase of quit option
  const string LOWER_QUIT = "q";   // Lowercase of quit option
  const string NEXT_INCR = "N";    // Uppercase of next option
  const string LOWER_NEXT = "n";   // Lowercase of next option

  int currBook = 0;                // Increment of current displayed book
  int currIncr = INCR;             // Current increment of highest displayed book
  string userInput = "N";          // User's choice to continue or quit displaying

  // Loop to continue incrementing until user chooses to quit
  while (userInput != QUIT_LOOP && userInput != LOWER_QUIT)
  {
    // Continue displaying each book until it reaches the current increment
    while(currBook < currIncr)
    {
      cout << currBook+1 <<". "<<m_bookCatalog[currBook].GetTitle()<<" ("<<m_bookCatalog[currBook].GetYear()<<") by ";
      cout <<m_bookCatalog[currBook].GetAuthor()<<" with a score of "<<m_bookCatalog[currBook].GetScore()<< endl;
      currBook++;
    }

    // Check if user wants to display next set or quit
    cout << "N for Next, Q to Quit" << endl;
    cin >> userInput;

    // Input validation
    while (userInput != NEXT_INCR && userInput != LOWER_NEXT && userInput != QUIT_LOOP && userInput != LOWER_QUIT)
    {
      cout << "That is an invalid response, please try again. " << endl;
      cin >> userInput;
    }

    // Increasing the increment
    currIncr = currIncr + INCR;

    // Bounds checking for last five books of proj2_books.txt so they display properly
    if (currIncr > NUM_BOOKS)
    {
      currIncr = NUM_BOOKS;
    }
  }
}


// SearchCatalog
// Loops through the catelog to see if a provided book is in it
void Library::SearchCatalog()
{
  string userSearch;         // Title the user wants to search for
  bool bookFound = false;    // Whether any book with that title is in the catelog or not
  size_t found;              // Checks if user's string is found in m_bookCatalog
  
  // Intake the part of title user would like to search for
  cout << "What title would you like to search for?" << endl;
  cin.ignore();
  getline(cin, userSearch);

  // Looping through entire catelog of books to see what matches
  for (int i = 0; i < NUM_BOOKS; i++)
  {
    
    // Checking the title to see if it matches the user's string
    found = m_bookCatalog[i].GetTitle().find(userSearch);
    
    // If found == string::npos then the string is not present
    // Otherwise i.e. found != string::npos, it is present
    if (found != string::npos)
    {
      cout << i+1 <<". "<<m_bookCatalog[i].GetTitle()<<" ("<<m_bookCatalog[i].GetYear()<<") by ";
      cout <<m_bookCatalog[i].GetAuthor()<<" with a score of "<<m_bookCatalog[i].GetScore()<< endl;
      bookFound = true;
    }
    
  }
  
  // If bookFound did not return true
  if (bookFound == false)
  {
    cout << "No books with that title found" << endl;
  }
  
}


// AddBook
// Adds a desired book to waitlist if it is a valid choice and not in the list already
void Library::AddBook()
{
  const int DISPLAY_BOOKS = -1;    // Menu choice to display books
  const int START_LIBRARY = 0;     // First index of the library
  const int OUTSIDE_BOUNDS = -1;   // Outside bounds of while loop so it continues
  
  int userBook = OUTSIDE_BOUNDS;   // Index of the book the user wants to add to the wait list

  // To first check if there are any more spaces for new books on the wait list
  if (m_waitCount >= MAX_WAIT)
  {
    cout << "No additional books can be added to the wait list." << endl;

    // Setting user book so that the while loop is skipped
    userBook = START_LIBRARY;
  }
  
  // Looping while the user's choice of book is out of the bounds of the library
  while (userBook < START_LIBRARY || userBook > NUM_BOOKS)
  {
    cout << "Which book would you like to add? (-1 for list)" << endl;
    cin >> userBook;

    // If user chooses to display the books
    if (userBook == DISPLAY_BOOKS)
    {
      Library::DisplayBooks();
    }

    // Input validation
    else if (userBook > NUM_BOOKS || userBook <= START_LIBRARY)
    {
      cout << "Invalid number" << endl;
      // So the while loop continues, resetting userBook
      userBook = OUTSIDE_BOUNDS;
    }

    // If desired book is already on the waitlist
    else if (Library::BookExist(m_bookCatalog[userBook-1]))
    {
      cout << m_bookCatalog[userBook-1].GetTitle() << " already on the Wait List." << endl;
      // So the while loop continues, resetting userBook
      userBook = OUTSIDE_BOUNDS;
    }

    // If book would be a valid addition to wait list
    else
    {
      // Adding book to waitlist and incrementing the number of books on the waitlist
      // Make userBook equal to its' actual index in the catelog
      userBook = userBook - 1;
      m_waitList[m_waitCount] = m_bookCatalog[userBook];
      m_waitCount++;  
    }
  }
}


// BookExist
// Checks if a specific book is already in the waitlist
bool Library::BookExist(Book book)
{
  int increment = 0;      // Index of current waitlist object
  size_t found;           // Value to determine if title has been found

  // Loops through each book in the waitlist
  while (increment < MAX_WAIT)
  {
    // Checking if same title is in the waitlist
    found = m_waitList[increment].GetTitle().find(book.GetTitle());

    // If the book is found, returns true
    if (found != string::npos)
    {
      return true;
    }

    // If the book is not found, moves to the next book
    else
    {
      increment++;
    }
  }

  // After loop has completed (without any matches) returns that the book did not exist in waitlist
  return false;
  
}


// DisplayWaitList
// Displays contents of the current waitlist
void Library::DisplayWaitList()
{
  cout << "**Current Waitlist**" << endl; 

  // Loops through each object in the waitlist up until the current count of the objects in the list
  for (int i = 0; i < m_waitCount; i++)
  {
    // Displaying index and calling DisplayBook() to display the book's attributes
    cout << i+1;
    m_waitList[i].DisplayBook();
  }
}
