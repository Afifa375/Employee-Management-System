#include <iostream>
#include <string>
using namespace std;

// EMPLOYEE CLASS 
class Employee {
public:
    int empID;
    string name;
    string department;
    float salary;
    string address;
    string contact;

    Employee* left;
    Employee* right;

    // Default Constructor
    Employee() {
        empID = 0;
        salary = 0;
        left = right = nullptr;
    }

    // Create New Node
    Employee* createNode(int id, string n, string dept, float sal,
        string addr, string cont) {
        Employee* newNode = new Employee();
        newNode->empID = id;
        newNode->name = n;
        newNode->department = dept;
        newNode->salary = sal;
        newNode->address = addr;
        newNode->contact = cont;
        newNode->left = newNode->right = nullptr;
        return newNode;
    }

    // INSERT FUNCTION
    Employee* insert(Employee* root, int id, string n, string dept,
        float sal, string addr, string cont) {

        // Agar tree empty ho
        if (root == nullptr)
            return createNode(id, n, dept, sal, addr, cont);

        // Left side
        if (id < root->empID)
            root->left = insert(root->left, id, n, dept, sal, addr, cont);

        // Right side
        else if (id > root->empID)
            root->right = insert(root->right, id, n, dept, sal, addr, cont);

        // Duplicate ID
        else
            cout << "Employee with this ID already exists!\n";

        return root;
    }

    //  SEARCH FUNCTION 
    Employee* search(Employee* root, int id) {
        if (root == nullptr || root->empID == id)
            return root;

        if (id < root->empID)
            return search(root->left, id);
        else
            return search(root->right, id);
    }

    //  FIND MIN
    Employee* findMin(Employee* root) {
        while (root != nullptr && root->left != nullptr)
            root = root->left;
        return root;
    }

    //  DELETE FUNCTION 
    Employee* deleteNode(Employee* root, int id) {

        if (root == nullptr)
            return root;

        if (id < root->empID)
            root->left = deleteNode(root->left, id);

        else if (id > root->empID)
            root->right = deleteNode(root->right, id);

        else {
            // Case 1: No left child
            if (root->left == nullptr) {
                Employee* temp = root->right;
                delete root;
                return temp;
            }

            // Case 2: No right child
            else if (root->right == nullptr) {
                Employee* temp = root->left;
                delete root;
                return temp;
            }

            // Case 3: Two children
            Employee* temp = findMin(root->right);
            root->empID = temp->empID;
            root->name = temp->name;
            root->department = temp->department;
            root->salary = temp->salary;
            root->address = temp->address;
            root->contact = temp->contact;

            root->right = deleteNode(root->right, temp->empID);
        }
        return root;
    }

    // INORDER DISPLAY 
    void inorder(Employee* root) {
        if (root != nullptr) {
            inorder(root->left);

            cout << "\nID: " << root->empID
                << "\nName: " << root->name
                << "\nDepartment: " << root->department
                << "\nSalary: " << root->salary
                << "\nAddress: " << root->address
                << "\nContact: " << root->contact
                << "\n---------";

            inorder(root->right);
        }
    }
};

//  MAIN FUNCTION 
int main() {

    Employee e;
    Employee* root = nullptr;

    int choice, id;
    string name, dept, address, contact;
    float salary;

    do {
        cout << "\n\n====== EMPLOYEE MANAGEMENT SYSTEM ======\n";
        cout << "1. Add Employee\n";
        cout << "2. Search Employee\n";
        cout << "3. Delete Employee\n";
        cout << "4. Display All Employees\n";
        cout << "0. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;
        cin.ignore();

        switch (choice) {

        case 1:
            cout << "Enter Employee ID: ";
            cin >> id;
            cin.ignore();

            cout << "Enter Name: ";
            getline(cin, name);

            cout << "Enter Department: ";
            getline(cin, dept);

            cout << "Enter Salary: ";
            cin >> salary;
            cin.ignore();

            cout << "Enter Address: ";
            getline(cin, address);

            cout << "Enter Contact: ";
            getline(cin, contact);

            root = e.insert(root, id, name, dept, salary, address, contact);
            break;

        case 2:
            cout << "Enter Employee ID to search: ";
            cin >> id;

            {
                Employee* emp = e.search(root, id);
                if (emp != nullptr) {
                    cout << "\nEmployee Found!\n";
                    cout << "ID: " << emp->empID
                        << "\nName: " << emp->name
                        << "\nDepartment: " << emp->department
                        << "\nSalary: " << emp->salary
                        << "\nAddress: " << emp->address
                        << "\nContact: " << emp->contact;
                }
                else {
                    cout << "Employee Not Found!";
                }
            }
            break;

        case 3:
            cout << "Enter Employee ID to delete: ";
            cin >> id;
            root = e.deleteNode(root, id);
            cout << "Employee deleted (if existed).";
            break;

        case 4:
            cout << "\nEMPLOYEE LIST (Sorted by ID):";
            e.inorder(root);
            break;

        case 0:
            cout << "Exiting Program...";
            break;

        default:
            cout << "Invalid Choice!";
        }

    } while (choice != 0);

    return 0;
}
