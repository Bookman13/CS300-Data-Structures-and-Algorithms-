//============================================================================
// Name        : ProjectTwo.cpp
// Author      : Uchenna Nwaogbe
// Course      : CS 300 Data Structures and Algorithms
// Description : ABCU Advising Assistance Program. Loads the Computer Science
//               course catalog from a CSV file into a binary search tree,
//               prints an alphanumeric course list, and prints a course's
//               title and prerequisites.
//
// Design notes (from Project One):
//   * A binary search tree keyed by course number gives the sorted course
//     list with an O(n) in-order traversal and O(log n) average lookups.
//   * The catalog file is close to sorted, so inserting it in file order
//     would make the tree a long chain. After a file is validated, the tree
//     is rebuilt as a balanced tree so lookups stay O(log n).
//   * Each file is loaded into a temporary tree. The active catalog is
//     replaced only if the new file passes validation, so an invalid file
//     never erases courses that are already loaded.
//============================================================================

#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

using namespace std;

//============================================================================
// Course data
//============================================================================

// Holds the data from one line of the course file
struct Course {
    string courseNumber;           // e.g., "CSCI200"
    string courseTitle;            // e.g., "Data Structures"
    vector<string> prerequisites;  // course numbers; may be empty
};

//============================================================================
// String helpers
//============================================================================

// Removes leading and trailing whitespace (including '\r' from Windows
// line endings and the UTF-8 byte order mark some editors add)
string trim(const string& text) {
    const string whitespace = " \t\r\n\v\f";
    string result = text;

    // strip a UTF-8 byte order mark if the text starts with one
    if (result.size() >= 3 &&
        static_cast<unsigned char>(result[0]) == 0xEF &&
        static_cast<unsigned char>(result[1]) == 0xBB &&
        static_cast<unsigned char>(result[2]) == 0xBF) {
        result.erase(0, 3);
    }

    size_t first = result.find_first_not_of(whitespace);
    if (first == string::npos) {
        return "";
    }
    size_t last = result.find_last_not_of(whitespace);
    return result.substr(first, last - first + 1);
}

// Returns an uppercase copy so "csci200" matches "CSCI200"
string toUpper(const string& text) {
    string result = text;
    for (char& ch : result) {
        ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    }
    return result;
}

// Splits a line into trimmed tokens at each comma
vector<string> splitLine(const string& line) {
    vector<string> tokens;
    string currentToken;

    for (char ch : line) {
        if (ch == ',') {
            tokens.push_back(trim(currentToken));
            currentToken.clear();
        }
        else {
            currentToken += ch;
        }
    }
    tokens.push_back(trim(currentToken));  // last token on the line

    return tokens;
}

//============================================================================
// Binary search tree of courses, ordered by course number
//============================================================================

class CourseTree {

private:
    // One node holds one course and links to smaller and larger courses
    struct Node {
        Course course;
        Node* left;
        Node* right;

        explicit Node(const Course& aCourse)
            : course(aCourse), left(nullptr), right(nullptr) {}
    };

    Node* root;
    int size;

    // Places a course in the subtree below node (recursive)
    void addNode(Node* node, const Course& course) {
        if (course.courseNumber < node->course.courseNumber) {
            if (node->left == nullptr) {
                node->left = new Node(course);
            }
            else {
                addNode(node->left, course);
            }
        }
        else {
            if (node->right == nullptr) {
                node->right = new Node(course);
            }
            else {
                addNode(node->right, course);
            }
        }
    }

    // Visits nodes left, node, right, so courses come out in sorted order
    void collectInOrder(Node* node, vector<Course>& courses) const {
        if (node != nullptr) {
            collectInOrder(node->left, courses);
            courses.push_back(node->course);
            collectInOrder(node->right, courses);
        }
    }

    // Builds a balanced subtree from sorted courses[low..high] by making the
    // middle course the subtree's root
    Node* buildBalanced(const vector<Course>& courses, int low, int high) {
        if (low > high) {
            return nullptr;
        }
        int middle = low + (high - low) / 2;
        Node* node = new Node(courses[middle]);
        node->left = buildBalanced(courses, low, middle - 1);
        node->right = buildBalanced(courses, middle + 1, high);
        return node;
    }

    // Frees every node in a subtree (children before their parent)
    void destroyTree(Node* node) {
        if (node != nullptr) {
            destroyTree(node->left);
            destroyTree(node->right);
            delete node;
        }
    }

public:
    CourseTree() : root(nullptr), size(0) {}

    ~CourseTree() {
        clear();
    }

    // The tree owns its nodes, so copying is disabled to prevent two trees
    // from deleting the same nodes
    CourseTree(const CourseTree&) = delete;
    CourseTree& operator=(const CourseTree&) = delete;

    // Adds a course. Returns false if the course number is already stored,
    // because a duplicate could never be reached by a search.
    bool insert(const Course& course) {
        if (find(course.courseNumber) != nullptr) {
            return false;
        }

        if (root == nullptr) {
            root = new Node(course);
        }
        else {
            addNode(root, course);
        }
        ++size;
        return true;
    }

    // Returns a pointer to the matching course, or nullptr if not found
    const Course* find(const string& courseNumber) const {
        Node* current = root;

        while (current != nullptr) {
            if (courseNumber == current->course.courseNumber) {
                return &current->course;
            }
            // smaller numbers are to the left, larger to the right
            current = (courseNumber < current->course.courseNumber)
                ? current->left
                : current->right;
        }
        return nullptr;
    }

    // Returns every course in alphanumeric order
    vector<Course> inOrder() const {
        vector<Course> courses;
        courses.reserve(size);
        collectInOrder(root, courses);
        return courses;
    }

    // Rebuilds the tree so its height is about log n
    void rebalance() {
        vector<Course> sortedCourses = inOrder();
        destroyTree(root);
        root = buildBalanced(sortedCourses, 0,
                             static_cast<int>(sortedCourses.size()) - 1);
    }

    // Exchanges contents with another tree in O(1)
    void swap(CourseTree& other) {
        std::swap(root, other.root);
        std::swap(size, other.size);
    }

    // Removes every course
    void clear() {
        destroyTree(root);
        root = nullptr;
        size = 0;
    }

    int getSize() const {
        return size;
    }

    bool isEmpty() const {
        return root == nullptr;
    }
};

//============================================================================
// Loading and validating the course file
//============================================================================

/**
 * Reads a course file into a temporary tree and validates it. The active
 * catalog is replaced only if the whole file is valid.
 *
 * Checks: the file opens and contains courses; every line has a course
 * number and title; course numbers are unique; no prerequisite field is
 * empty between other values; no course lists itself as a prerequisite;
 * and every prerequisite exists as a course somewhere in the file.
 *
 * @param fileName path to the CSV course file
 * @param courses  the active catalog, replaced on success
 * @return true if the file was valid and loaded
 */
bool loadCourses(const string& fileName, CourseTree& courses) {
    ifstream file(fileName);
    if (!file.is_open()) {
        cout << "Error: cannot open file \"" << fileName << "\"." << endl;
        return false;
    }

    // Read every line first so blank lines at the very end of the file
    // can be ignored while blank lines between courses are reported
    vector<string> lines;
    string line;
    while (getline(file, line)) {
        lines.push_back(line);
    }
    if (file.bad()) {
        cout << "Error: the file could not be read completely." << endl;
        return false;
    }
    file.close();

    while (!lines.empty() && trim(lines.back()).empty()) {
        lines.pop_back();
    }

    CourseTree candidate;           // temporary tree for the new catalog
    vector<string> loadedNumbers;   // course numbers, for the second pass
    bool isValid = true;

    // ---- Pass 1: parse, validate, and store each line ----
    for (size_t i = 0; i < lines.size(); ++i) {
        int lineNumber = static_cast<int>(i) + 1;

        if (trim(lines[i]).empty()) {
            cout << "Format error on line " << lineNumber
                 << ": blank line, course number and title are missing." << endl;
            isValid = false;
            continue;
        }

        vector<string> tokens = splitLine(lines[i]);

        // Trailing empty fields are padding (e.g., "MATH201,Discrete
        // Mathematics,,"), so remove them before checking the line
        while (tokens.size() > 2 && tokens.back().empty()) {
            tokens.pop_back();
        }

        if (tokens.size() < 2 || tokens[0].empty() || tokens[1].empty()) {
            cout << "Format error on line " << lineNumber
                 << ": a course number and title are required." << endl;
            isValid = false;
            continue;
        }

        string number = toUpper(tokens[0]);

        // Check for a duplicate before creating the course object
        if (candidate.find(number) != nullptr) {
            cout << "Format error on line " << lineNumber
                 << ": duplicate course number " << number << "." << endl;
            isValid = false;
            continue;
        }

        // Create one course object from this line
        Course newCourse;
        newCourse.courseNumber = number;
        newCourse.courseTitle = tokens[1];

        bool recordValid = true;
        for (size_t t = 2; t < tokens.size(); ++t) {
            if (tokens[t].empty()) {
                // an empty field between two prerequisites
                cout << "Format error on line " << lineNumber
                     << ": empty prerequisite field." << endl;
                recordValid = false;
            }
            else {
                newCourse.prerequisites.push_back(toUpper(tokens[t]));
            }
        }
        if (!recordValid) {
            isValid = false;
            continue;
        }

        candidate.insert(newCourse);
        loadedNumbers.push_back(number);
    }

    if (loadedNumbers.empty()) {
        cout << "Error: the file contains no valid course records." << endl;
        isValid = false;
    }

    // ---- Pass 2: every prerequisite must be another course in the file ----
    // Runs after the whole file is read, so a prerequisite defined on a
    // later line than the course that lists it is still found.
    for (const string& number : loadedNumbers) {
        const Course* course = candidate.find(number);

        for (const string& prereq : course->prerequisites) {
            if (prereq == course->courseNumber) {
                cout << "Format error: course " << course->courseNumber
                     << " lists itself as a prerequisite." << endl;
                isValid = false;
            }
            else if (candidate.find(prereq) == nullptr) {
                cout << "Format error: prerequisite " << prereq << " for "
                     << course->courseNumber << " does not exist in the file."
                     << endl;
                isValid = false;
            }
        }
    }

    if (!isValid) {
        if (courses.isEmpty()) {
            cout << "The file was not loaded. Please correct it and try again."
                 << endl;
        }
        else {
            cout << "The file was not loaded. The previously loaded courses "
                 << "are still available." << endl;
        }
        return false;   // candidate frees its own nodes when it goes away
    }

    candidate.rebalance();   // keep lookups O(log n) for nearly sorted files
    courses.swap(candidate); // the old catalog is freed with candidate
    return true;
}

//============================================================================
// Printing
//============================================================================

// Option 2: prints every course in alphanumeric order
void printCourseList(const CourseTree& courses) {
    cout << "Here is a sample schedule:" << endl << endl;

    for (const Course& course : courses.inOrder()) {
        cout << course.courseNumber << ", " << course.courseTitle << endl;
    }
    cout << endl;
}

// Option 3: prints one course's title and its prerequisites' numbers and titles
void printCourse(const CourseTree& courses, const string& courseNumber) {
    const Course* course = courses.find(courseNumber);

    if (course == nullptr) {
        cout << "Course " << courseNumber << " was not found." << endl << endl;
        return;
    }

    cout << course->courseNumber << ", " << course->courseTitle << endl;

    if (course->prerequisites.empty()) {
        cout << "Prerequisites: None" << endl;
    }
    else {
        // First line matches the sample output: the prerequisite numbers
        cout << "Prerequisites: ";
        for (size_t i = 0; i < course->prerequisites.size(); ++i) {
            if (i > 0) {
                cout << ", ";
            }
            cout << course->prerequisites[i];
        }
        cout << endl;

        // Then each prerequisite's title, looked up in the tree, so the
        // advisor sees both the course numbers and titles
        for (const string& prereq : course->prerequisites) {
            const Course* prereqCourse = courses.find(prereq);
            if (prereqCourse != nullptr) {
                cout << "    " << prereqCourse->courseNumber << ", "
                     << prereqCourse->courseTitle << endl;
            }
        }
    }
    cout << endl;
}

//============================================================================
// Menu and user input
//============================================================================

void displayMenu() {
    cout << "    1. Load Data Structure." << endl;
    cout << "    2. Print Course List." << endl;
    cout << "    3. Print Course." << endl;
    cout << "    9. Exit" << endl << endl;
    cout << "What would you like to do? ";
}

// Reads a whole line so stray input cannot leave the menu in a bad state.
// Returns false if input has ended (for example, the console was closed).
bool readLine(string& input) {
    if (!getline(cin, input)) {
        return false;
    }
    input = trim(input);
    return true;
}

// Converts menu input to a number. Returns false if it is not a whole number.
bool parseChoice(const string& input, int& choice) {
    if (input.empty() || input.size() > 9) {
        return false;
    }
    for (char ch : input) {
        if (!isdigit(static_cast<unsigned char>(ch))) {
            return false;
        }
    }
    choice = stoi(input);
    return true;
}

int main() {
    CourseTree courses;
    string input;
    int choice = 0;

    cout << "Welcome to the course planner." << endl << endl;

    while (choice != 9) {
        displayMenu();

        if (!readLine(input)) {
            break;  // input ended; exit cleanly
        }

        if (!parseChoice(input, choice)) {
            if (!input.empty()) {
                cout << input << " is not a valid option. ";
            }
            cout << "Please enter 1, 2, 3, or 9." << endl << endl;
            choice = 0;
            continue;
        }

        switch (choice) {

        case 1: {
            cout << "Enter the name of the course data file: ";
            string fileName;
            if (!readLine(fileName)) {
                choice = 9;
                break;
            }

            // allow a path pasted with surrounding quotes
            if (fileName.size() >= 2 && fileName.front() == '"' &&
                fileName.back() == '"') {
                fileName = fileName.substr(1, fileName.size() - 2);
            }

            if (fileName.empty()) {
                cout << "Please enter a file name." << endl << endl;
                break;
            }

            if (loadCourses(fileName, courses)) {
                cout << courses.getSize() << " courses loaded." << endl;
            }
            cout << endl;
            break;
        }

        case 2:
            if (courses.isEmpty()) {
                cout << "Please load the course data first (option 1)."
                     << endl << endl;
            }
            else {
                printCourseList(courses);
            }
            break;

        case 3: {
            if (courses.isEmpty()) {
                cout << "Please load the course data first (option 1)."
                     << endl << endl;
                break;
            }

            cout << "What course do you want to know about? ";
            string courseNumber;
            if (!readLine(courseNumber)) {
                choice = 9;
                break;
            }
            courseNumber = toUpper(courseNumber);

            if (courseNumber.empty()) {
                cout << "Please enter a course number." << endl << endl;
            }
            else {
                printCourse(courses, courseNumber);
            }
            break;
        }

        case 9:
            break;

        default:
            cout << choice << " is not a valid option." << endl << endl;
            break;
        }
    }

    cout << "Thank you for using the course planner!" << endl;
    return 0;
}
