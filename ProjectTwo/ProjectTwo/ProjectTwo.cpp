//============================================================================
// Name        : ProjectTwo.cpp
// Author      : Nikki Misustin
// Version     : 1.0
//============================================================================

#include <algorithm>
#include <climits>
#include <iostream>
#include <string> // atoi
#include <time.h>
#include <vector>
#include <fstream>
#include <sstream>

using namespace std;
//define structure to hold course information
struct Course {
    string courseNumber;
    string courseName;
    vector<string> prerequisites;
};
//define structure for tree node
struct Node {
    Course course;
    Node* left;
    Node* right;
    //default constructor
    Node() {
        left = nullptr;
        right = nullptr;
    }
    //initialize with a course
    Node(Course aCourse) :
        Node() {
        course = aCourse;
    }
};
//Binary search tree class
class BinarySearchTree {

private:
    Node* root;

    void addNode(Node* node, Course course);
    void inOrder(Node* node);

public:
    BinarySearchTree();
    virtual ~BinarySearchTree();
    void InOrder();
    void Insert(Course course);
    Course Search(string courseNumber);
};
//Default Binary Search Tree Constructor
BinarySearchTree::BinarySearchTree() {
    root = nullptr;
}
//Destructor
BinarySearchTree::~BinarySearchTree() {
    delete root;
}
//Traverse tree in order
void BinarySearchTree::InOrder() {
    inOrder(root);
}
//Insert a course
void BinarySearchTree::Insert(Course course) {
    if (root == nullptr) {
        root = new Node(course);
    }
    else {
        addNode(root, course);
    }
}
//Search for a course
Course BinarySearchTree::Search(string courseNumber) {
    //initialize current node as equal to the root
    Node* curr = new Node();
    curr = this->root;
    //loop until the bottom of the tree is reached or matching node is found
    while (curr != NULL) {
        //if match is found return current bid
        if (curr->course.courseNumber == courseNumber) {
            return curr->course;
        }
        //if course is smaller than current node traverse left
        else if (curr->course.courseNumber > courseNumber) {
            curr = curr->left;
        }
        //else traverse right
        else {
            curr = curr->right;
        }
    }
}
//add node to binary search tree
void BinarySearchTree::addNode(Node* node, Course course) {
    //if node is larger add left
    if (node->course.courseNumber > course.courseNumber) {
        //if there is no left node
        if (node->left == nullptr) {
            //this node becomes the left node
            node->left = new Node(course);
        }
        //else recurse down the left node
        else {
            this->addNode(node->left, course);
        }
    }
    //else
    else {
        //if there is no right node
        if (node->right == nullptr) {
            //this node becomes the right node
            node->right = new Node(course);
        }
        //else recurse down the right node
        else {
            this->addNode(node->right, course);
        }
    }
}
void BinarySearchTree::inOrder(Node* node) {
    //check if node is nullptr
    if (node == nullptr) {
        return;
    }
    //inOrder left node
    inOrder(node->left);
    //print course information
    cout << node->course.courseNumber << ", " << node->course.courseName << endl;
    //inOrder right
    inOrder(node->right);
}
//load csv course files
void loadCourses(string filename, BinarySearchTree* courseLibrary) {
    //open csv file
    ifstream file(filename);
    //check if csv file is open
    if (!file.is_open()) {
        cerr << "Failed to open file: " << filename << endl;
    }
    else {
        string line = "";
        while (getline(file, line)) {
            //local temporary variables
            string courseNumber;
            string courseName;
            vector<string> prerequisites;
            string temp;
            Course course;
            //read the courseNumber and courseName from csv file and add to the course object
            stringstream inputString(line);
            getline(inputString, courseNumber, ',');
            course.courseNumber = courseNumber;
            getline(inputString, courseName, ',');
            course.courseName = courseName;
            //loop through prerequisites in rest of line
            while (getline(inputString, temp, '\n')) {
                //stream for prerequisites
                stringstream spre(temp);
                //read each individual prerequisite
                while (getline(spre, temp, ',')) {
                    prerequisites.push_back(temp);
                }
            }
            //add the prerequisites to the course object
            course.prerequisites = prerequisites;
            //add course to course library
            courseLibrary->Insert(course);
        }
    }
}
//print individual course
void printCourse(Course course) {
    cout << course.courseNumber << ", " << course.courseName << endl;
    //check for prerequisites
    if (course.prerequisites.front() != "") {
        cout << "Prerequisites: ";
        //loop through and print prerequisites
        for (auto i : course.prerequisites) {
            cout << i << " ";
        }
        cout << endl;
    }
    
}

int main(int argc, char* argv[])
{
    //initialize course library vector
    BinarySearchTree* courseLibrary;
    courseLibrary = new BinarySearchTree();
    int choice = 0;
    while (choice != 9) {
        cout << "Welcome to the course planner." << endl << endl;
        cout << "1. Load Data Structure." << endl;
        cout << "2. Print Course List." << endl;
        cout << "3. Print Course." << endl;
        cout << "9. Exit" << endl << endl;
        cout << "What would you like to do" << endl;
        cin >> choice;

        if (choice == 1) {
            loadCourses("CS 300 ABCU_Advising_Program_Input.csv", courseLibrary);
            cout << "Courses loaded." << endl;
        }
        else if (choice == 2) {
            courseLibrary->InOrder();
        }
        else if (choice == 3) {
            string userCourse;
            cout << "What course do you want to know about?" << endl;
            cin >> userCourse;
            Course found = courseLibrary->Search(userCourse);
            printCourse(found);
        }
        else if (choice == 9) {
            cout << "Thank you for using the course planner!" << endl;
        }
        else {
            cout << choice << " is not a valid option." << endl;
        }
    }
}


