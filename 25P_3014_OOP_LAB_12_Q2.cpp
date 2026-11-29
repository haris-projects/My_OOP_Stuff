#include <iostream>
#include <iomanip>
using namespace std;

class Matrix {
private:
    double** grid;
    int rows;
    int cols;

    // helper: allocate rows x cols and set everything to 0.0
    void allocate() {
        grid = new double*[rows];
        for (int i = 0; i < rows; i++) {
            grid[i] = new double[cols];
            for (int j = 0; j < cols; j++)
                grid[i][j] = 0.0;
        }
    }

    // helper: free all rows, then the pointer array
    void release() {
        for (int i = 0; i < rows; i++)
            delete[] grid[i];
        delete[] grid;
        grid = nullptr;
    }

public:
    // Constructor
    Matrix(int r, int c) : grid(nullptr), rows(r), cols(c) {
        if (r <= 0 || c <= 0)
            throw invalid_argument("Matrix dimensions must be positive");
        allocate();
    }

    // Destructor
    ~Matrix() {
        release();
    }

    // Deep copy constructor
    Matrix(const Matrix &other) : grid(nullptr), rows(other.rows), cols(other.cols) {
        allocate();
        for (int i = 0; i < rows; i++)
            for (int j = 0; j < cols; j++)
                grid[i][j] = other.grid[i][j];
    }

    // Deep copy assignment
    Matrix& operator=(const Matrix &rhs) {
        if (this == &rhs)          // self-assignment guard
            return *this;

        release();                 // free old memory
        rows = rhs.rows;
        cols = rhs.cols;
        allocate();                // new memory of the right size
        for (int i = 0; i < rows; i++)
            for (int j = 0; j < cols; j++)
                grid[i][j] = rhs.grid[i][j];
        return *this;
    }

    // mat(r, c) = 5.5;
    double& operator()(int r, int c) {
        if (r < 0 || r >= rows || c < 0 || c >= cols)
            throw out_of_range("Matrix index out of range");
        return grid[r][c];
    }

    // read-only version for const matrices
    double operator()(int r, int c) const {
        if (r < 0 || r >= rows || c < 0 || c >= cols)
            throw out_of_range("Matrix index out of range");
        return grid[r][c];
    }

    // A + B  (same dimensions)
    Matrix operator+(const Matrix &rhs) const {
        if (rows != rhs.rows || cols != rhs.cols)
            throw invalid_argument("Addition needs identical dimensions");

        Matrix result(rows, cols);
        for (int i = 0; i < rows; i++)
            for (int j = 0; j < cols; j++)
                result.grid[i][j] = grid[i][j] + rhs.grid[i][j];
        return result;
    }

    // A * B  (this->cols == rhs.rows)
    Matrix operator*(const Matrix &rhs) const {
        if (cols != rhs.rows)
            throw invalid_argument("Multiplication needs this->cols == rhs.rows");

        Matrix result(rows, rhs.cols);
        for (int i = 0; i < rows; i++)
            for (int j = 0; j < rhs.cols; j++)
                for (int k = 0; k < cols; k++)
                    result.grid[i][j] += grid[i][k] * rhs.grid[k][j];
        return result;
    }

    // cout << mat
    friend ostream& operator<<(ostream &os, const Matrix &m) {
        os << fixed << setprecision(2);
        for (int i = 0; i < m.rows; i++) {
            for (int j = 0; j < m.cols; j++)
                os << setw(8) << m.grid[i][j];
            os << endl;
        }
        return os;
    }
};

int main() {
    // A is 2x3, B is 3x2
    Matrix A(2, 3);
    Matrix B(3, 2);

    // populate A using ()
    A(0, 0) = 1; A(0, 1) = 2; A(0, 2) = 3;
    A(1, 0) = 4; A(1, 1) = 5; A(1, 2) = 6;

    // populate B using ()
    B(0, 0) = 7;  B(0, 1) = 8;
    B(1, 0) = 9;  B(1, 1) = 10;
    B(2, 0) = 11; B(2, 1) = 12;

    cout << "Matrix A (2x3):" << endl << A << endl;
    cout << "Matrix B (3x2):" << endl << B << endl;

    // multiplication
    Matrix C = A * B;
    cout << "C = A * B (2x2):" << endl << C << endl;

    // addition
    Matrix S = A + A;
    cout << "A + A:" << endl << S << endl;

    // deep assignment test
    Matrix D(1, 1);
    D = C;                 // deep copy (D is resized to 2x2)
    D(0, 0) = -1;          // change D only
    cout << "After D = C and D(0,0) = -1:" << endl;
    cout << "C (must be unchanged):" << endl << C << endl;
    cout << "D (changed copy):" << endl << D << endl;

    // self-assignment test
    D = D;
    cout << "D after self-assignment (must be same):" << endl << D << endl;

    // edge cases
    try {
        A(5, 5) = 1.0;
    } catch (const out_of_range &e) {
        cout << "Caught: " << e.what() << endl;
    }

    try {
        Matrix bad = A + B;      // 2x3 + 3x2
    } catch (const invalid_argument &e) {
        cout << "Caught: " << e.what() << endl;
    }

    try {
        Matrix bad = A * A;      // 2x3 * 2x3
    } catch (const invalid_argument &e) {
        cout << "Caught: " << e.what() << endl;
    }

    return 0;
}