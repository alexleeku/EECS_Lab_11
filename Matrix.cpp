#include <iostream> //Includes library for input/ouput cin and cout
#include <fstream> //Includes library for file stream for file reading
#include <iomanip> //Includes library for formatting functions setw()
#include <vector> //Includes vector container (dynamic array)
#include <string> //Includes string library
#include <sstream> //Includes stringstream library for parsing input
using namespace std; //Uses standard namespace do you don't have to write out std

class Matrix { //Matrix class to represent square matrix
private:
    int N; //Stores size of matrix (NxN)
    vector<vector<int>> data; //2D vector to hold matrix elements

public:
    Matrix(int size = 0) : N(size), data(size, vector<int>(size, 0)) {} //Constructor that initializes empty matrix of given size

    int size() const { return N; } //Function to return matrix size

    void read(ifstream &file) { //Function to read inout file stream to get matrix elements
        for (int i = 0; i < N; ++i) //Loops for rows
            for (int j = 0; j < N; ++j) //Loops for columns
                file >> data[i][j]; //Puts a value into the matrix at given space
    }

    void display() const { //Function to display matrix in a table
        for (const auto &row : data) { //Loops for rows
            for (int val : row) //Loops through elements in each row
                cout << setw(5) << val; //Prints the values with proper spacing
            cout << endl; //Goes to next row
        }
    }

    Matrix operator+(const Matrix &other) const { //Function for matrix addition
        Matrix result(N); //Creates result matrix with value 0
        for (int i = 0; i < N; ++i) //Loops for rows
            for (int j = 0; j < N; ++j) //Loops for columns
                result.data[i][j] = data[i][j] + other.data[i][j]; //Adds elements in the same place
        return result; //Returns updated matrix
    }

    Matrix operator*(const Matrix &other) const { //Function for matrix multiplication
        Matrix result(N); //Creates results matrix with value 0
        for (int i = 0; i < N; ++i) //Loops for rows
            for (int j = 0; j < N; ++j) //Loops for columns
                for (int k = 0; k < N; ++k) //Loops for shared dimension
                    result.data[i][j] += data[i][k] * other.data[k][j]; //Adds corresponding elements
        return result; //Returns updated matrix
    }

    void diagonalSums() const { //Function for diagonal sums
        int mainSum = 0, secondarySum = 0; //Initializes sums with starting value of 0
        for (int i = 0; i < N; ++i) { //Loops through rows
            mainSum += data[i][i]; //Adds main diagonal elements
            secondarySum += data[i][N - 1 - i]; //Adds secondary diagonal elements
        }
        cout << "Main diagonal sum: " << mainSum << endl; //Prints main diagonal sum
        cout << "Secondary diagonal sum: " << secondarySum << endl; //Prints secondary diagonal sum
    }

    Matrix swapRows(int r1 = 0, int r2 = 1) const { //Function to swap row 0 and row 1
        Matrix result = *this; //Copies original matrix
        if (r1 >= 0 && r1 < N && r2 >= 0 && r2 < N) //Checks if indices are valid
            swap(result.data[r1], result.data[r2]); //Swaps elements in rows 0 and 1
        return result; //Returns updated matrix
    }

    Matrix swapCols(int c1 = 0, int c2 = 1) const { //Function to swap column 0 and column 1
        Matrix result = *this; //Copies original matrix
        if (c1 >= 0 && c1 < N && c2 >= 0 && c2 < N) { //Checks if indices are valid
            for (int i = 0; i < N; ++i) //Loops for every row
                swap(result.data[i][c1], result.data[i][c2]); //Swaps elements in columns 0 and 1
        }
        return result; //Returns updated matrix
    }

    void updateValue(int r = 0, int c = 0, int val = 100) { //Function to update one element of the matrix
        if (r >= 0 && r < N && c >= 0 && c < N) //Checks if indices are valid
            data[r][c] = val; //Updates chosen element
        else
            cout << "Invalid indices!" << endl; //Prints error if invalid
    }
};

int main() { //Main function entry point
    string filename; //Variable that holds file name
    cout << "Enter input file name: "; //Prints message asking for file name
    cin >> filename; //Takes in file name

    ifstream file(filename); //Open file
    if (!file) { //If file fails to open
        cerr << "Error: Cannot open file." << endl; //Prints error message
        return 1; //Exits with error code
    }

    int N; //Variable that holds matrix size
    file >> N; //Reads matrix size from the file
    Matrix A(N), B(N); //Creates two (NxN) matrix objects
    A.read(file); //Reads matrix A from the file
    B.read(file); //Reads matrix B from the file

    cout << "\nMatrix A:\n"; //Prints message Matrix A
    A.display(); //Prints Matrix A
    cout << "\nMatrix B:\n"; //Prints message Matrix B
    B.display(); //Prints Matrix B

    cout << "\nA + B:\n"; //Prints message saying that its going to add matrices A and B
    (A + B).display(); //Prints the result of adding matrices A and B using overload

    cout << "\nA * B:\n"; //Prints message saying its going to multiply matrices A and B
    (A * B).display(); //Prints the result of multiplying matrices A and B using overload

    cout << "\nDiagonal sums of A:\n"; //Prints message saying Diagonal sums of A:
    A.diagonalSums(); //Prints diagonal sums of A

    cout << "\nSwapping rows 0 and 1 in A:\n"; //Prints message that rows 0 and 1 of A are going to be swapped
    A.swapRows(0, 1).display(); //Prints matrix with rows 0 and 1 swapped

    cout << "\nSwapping columns 0 and 1 in B:\n"; //Prints message that columns 0 and 1 of B are going to be swapped
    B.swapCols(0, 1).display(); //Prints matrix with columns 0 and 1 swapped

    string input; //Variable to store input as a string
    char matrixChoice; //Variable to store which matrix should be updated
    int row, col, value; //Variables to store desired row, column, and value

    cin.ignore(); //Clears line to avoid getline errors
    cout << "\nDo you want to update a matrix element? (y/n): "; //Prints question as to whether or not the user wants to update a matrix
    getline(cin, input); //Reads user response

    while (input == "y" || input == "Y") { //If user inputs y or Y
        cout << "Which matrix do you want to update? (A/B) [default A]: "; //Prints question asking which matrix they want to manipulate
        getline(cin, input); //Read matrix from user
        matrixChoice = input.empty() ? 'A' : input[0]; //If user doesn't in anything defaults to matrix A

        cout << "Enter row index (0-based) [default 0]: "; //Prints message asking for desired row to change
        getline(cin, input); //Reads user input
        row = input.empty() ? 0 : stoi(input); //Converts from string to int defaults to 0 if empty

        cout << "Enter column index (0-based) [default 0]: "; //Prints message asking for desired column to change
        getline(cin, input); //Reads user input
        col = input.empty() ? 0 : stoi(input); //Converts from string to int defaults to 0 if empty

        cout << "Enter new value [default 100]: "; //Prints message asking for desired new value
        getline(cin, input); //Reads user input
        value = input.empty() ? 100 : stoi(input); //Converts from string to integer defaults to 100 if left blank

        if (matrixChoice == 'A' || matrixChoice == 'a') { //If user input is a or A
            A.updateValue(row, col, value); //Updates chosen element in A
            cout << "\nUpdated matrix A:\n"; //Prints header for new matrix
            A.display(); //Prints new matrix
        } else if (matrixChoice == 'B' || matrixChoice == 'b') { //If user input is b or B
            B.updateValue(row, col, value); //Updates chosen element in B
            cout << "\nUpdated matrix B:\n"; //Prints header for new matrix
            B.display(); //Prints new matrix
        } else { //If input isn't a,A,b, or B
            cout << "Invalid matrix choice!" << endl; //Prints error message
        }

    }

    return 0; //Tells program to end
}

