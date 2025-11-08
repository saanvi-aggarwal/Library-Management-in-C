#include <stdio.h>
#include <string.h>

#define MAX_BOOKS 100
#define MAX_STUDENTS 100

// ---------- STRUCTURES ----------
typedef struct {
    int id;
    char title[50];
    char author[50];
    int available;    // 1 = available, 0 = issued
    int issuedCount;  // how many times issued
} Book;

typedef struct {
    int id;
    char name[50];
    int borrowedBookId; // -1 if none
} Student;

// ---------- GLOBAL VARIABLES ----------
Book books[MAX_BOOKS];
Student students[MAX_STUDENTS];
int bookCount = 0, studentCount = 0;
int nextBookId = 101, nextStudentId = 201;

// ---------- FUNCTION DECLARATIONS ----------
void addBook();
void addStudent();
void displayBooks();
void displayStudents();
void issueBook();
void returnBook();
void libraryStats();
void menu();
void clearBuffer();

// ---------- MAIN FUNCTION ----------
int main() {
    int choice;
    do {
        menu();
        printf("\nEnter your choice: ");
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a number.\n");
            clearBuffer();
            continue;
        }

        switch (choice) {
            case 1: addBook(); break;
            case 2: displayBooks(); break;
            case 3: addStudent(); break;
            case 4: displayStudents(); break;
            case 5: issueBook(); break;
            case 6: returnBook(); break;
            case 7: libraryStats(); break;
            case 0: printf("\nExiting Library System. Goodbye!\n"); break;
            default: printf("Invalid choice. Try again.\n");
        }
    } while (choice != 0);
    return 0;
}

// ---------- MENU ----------
void menu() {
    printf("\n====================================\n");
    printf("      LIBRARY MANAGEMENT SYSTEM\n");
    printf("====================================\n");
    printf("1. Add Book\n");
    printf("2. Display All Books\n");
    printf("3. Add Student\n");
    printf("4. Display All Students\n");
    printf("5. Issue Book\n");
    printf("6. Return Book\n");
    printf("7. View Statistics\n");
    printf("0. Exit\n");
    printf("====================================\n");
}

// ---------- CLEAR INPUT ----------
void clearBuffer() {
    while (getchar() != '\n');
}

// ---------- ADD BOOK ----------
void addBook() {
    if (bookCount >= MAX_BOOKS) {
        printf("Library full. Cannot add more books.\n");
        return;
    }
    Book b;
    b.id = nextBookId++;
    clearBuffer();
    printf("Enter book title: ");
    fgets(b.title, sizeof(b.title), stdin);
    b.title[strcspn(b.title, "\n")] = '\0';
    printf("Enter author name: ");
    fgets(b.author, sizeof(b.author), stdin);
    b.author[strcspn(b.author, "\n")] = '\0';
    b.available = 1;
    b.issuedCount = 0;

    books[bookCount++] = b;
    printf("Book added successfully! (ID: %d)\n", b.id);
}

// ---------- ADD STUDENT ----------
void addStudent() {
    if (studentCount >= MAX_STUDENTS) {
        printf("Cannot add more students.\n");
        return;
    }
    Student s;
    s.id = nextStudentId++;
    clearBuffer();
    printf("Enter student name: ");
    fgets(s.name, sizeof(s.name), stdin);
    s.name[strcspn(s.name, "\n")] = '\0';
    s.borrowedBookId = -1;

    students[studentCount++] = s;
    printf("Student added successfully! (ID: %d)\n", s.id);
}

// ---------- DISPLAY BOOKS ----------
void displayBooks() {
    if (bookCount == 0) {
        printf("No books available.\n");
        return;
    }
    printf("\n%-5s %-25s %-20s %-10s %-10s\n", "ID", "Title", "Author", "Status", "Issued");
    printf("--------------------------------------------------------------\n");
    for (int i = 0; i < bookCount; i++) {
        printf("%-5d %-25s %-20s %-10s %-10d\n",
               books[i].id, books[i].title, books[i].author,
               books[i].available ? "Available" : "Issued",
               books[i].issuedCount);
    }
}

// ---------- DISPLAY STUDENTS ----------
void displayStudents() {
    if (studentCount == 0) {
        printf("No students registered.\n");
        return;
    }
    printf("\n%-5s %-25s %-10s\n", "ID", "Name", "Book ID");
    printf("-------------------------------------------\n");
    for (int i = 0; i < studentCount; i++) {
        printf("%-5d %-25s %-10d\n", students[i].id, students[i].name,
               students[i].borrowedBookId == -1 ? 0 : students[i].borrowedBookId);
    }
}

// ---------- ISSUE BOOK ----------
void issueBook() {
    int sid, bid;
    printf("Enter Student ID: ");
    scanf("%d", &sid);
    printf("Enter Book ID: ");
    scanf("%d", &bid);

    int sIndex = -1, bIndex = -1;
    for (int i = 0; i < studentCount; i++)
        if (students[i].id == sid) sIndex = i;
    for (int i = 0; i < bookCount; i++)
        if (books[i].id == bid) bIndex = i;

    if (sIndex == -1 || bIndex == -1) {
        printf("Invalid Student or Book ID.\n");
        return;
    }
    if (!books[bIndex].available) {
        printf("Book is already issued.\n");
        return;
    }
    if (students[sIndex].borrowedBookId != -1) {
        printf("This student already has a book.\n");
        return;
    }

    students[sIndex].borrowedBookId = bid;
    books[bIndex].available = 0;
    books[bIndex].issuedCount++;
    printf("Book '%s' issued to %s successfully.\n",
           books[bIndex].title, students[sIndex].name);
}

// ---------- RETURN BOOK ----------
void returnBook() {
    int sid;
    printf("Enter Student ID: ");
    scanf("%d", &sid);

    int sIndex = -1;
    for (int i = 0; i < studentCount; i++)
        if (students[i].id == sid) sIndex = i;

    if (sIndex == -1 || students[sIndex].borrowedBookId == -1) {
        printf("This student has no book to return.\n");
        return;
    }

    int bIndex = -1;
    for (int i = 0; i < bookCount; i++)
        if (books[i].id == students[sIndex].borrowedBookId) bIndex = i;

    if (bIndex != -1) {
        books[bIndex].available = 1;
        printf("Book '%s' returned by %s successfully.\n",
               books[bIndex].title, students[sIndex].name);
        students[sIndex].borrowedBookId = -1;
    }
}

// ---------- STATS ----------
void libraryStats() {
    int available = 0, issued = 0, topIndex = -1, maxIssue = 0;
    for (int i = 0; i < bookCount; i++) {
        if (books[i].available) available++;
        else issued++;
        if (books[i].issuedCount > maxIssue) {
            maxIssue = books[i].issuedCount;
            topIndex = i;
        }
    }

    printf("\n======= LIBRARY STATISTICS =======\n");
    printf("Total Books: %d\n", bookCount);
    printf("Total Students: %d\n", studentCount);
    printf("Books Available: %d\n", available);
    printf("Books Issued: %d\n", issued);
    if (topIndex != -1)
        printf("Most Issued Book: %s (%d times)\n", books[topIndex].title, maxIssue);
    printf("==================================\n");
}
