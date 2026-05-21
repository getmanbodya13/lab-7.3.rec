#include <iostream>
#include <iomanip>
#include <ctime>

using namespace std;

void CreateMatrix(int** a, int rows, int cols, int Low, int High, int i = 0, int j = 0);
void PrintMatrix(int** a, int rows, int cols, int i = 0, int j = 0);

int FindFirstRowWithPositive(int** a, int rows, int cols, int i = 0);
bool RowHasPositive(int** a, int cols, int row, int j = 0);

void CondenseMatrix(int**& a, int& rows, int& cols);
bool IsRowAllZero(int** a, int cols, int row, int j = 0);
bool IsColAllZero(int** a, int rows, int col, int i = 0);
void FillCondensedMatrix(int** a, int** newA, int rows, int cols, bool* keepRow, bool* keepCol, int i = 0, int j = 0, int newI = 0, int newJ = 0);
void FreeMatrixRows(int** a, int rows, int i = 0);

void CheckRowsToKeep(int** a, int rows, int cols, bool* keepRow, int& newRows, int i = 0);
void CheckColsToKeep(int** a, int rows, int cols, bool* keepCol, int& newCols, int j = 0);

#ifndef UNIT_TESTING
int main()
{
    srand((unsigned)time(NULL));
    int rows, cols;

    cout << "Rows = ";
    cin >> rows;
    cout << "Cols = ";
    cin >> cols;

    int** A = new int* [rows];
    for (int i = 0; i < rows; i++)
        A[i] = new int[cols];

    CreateMatrix(A, rows, cols, -1, 1);

    cout << "\nInitial Matrix:\n";
    PrintMatrix(A, rows, cols);

    int firstPositiveRow = FindFirstRowWithPositive(A, rows, cols);
    if (firstPositiveRow != -1)
        cout << "\nFirst row with a positive element: " << firstPositiveRow << endl;
    else
        cout << "\nNo rows with positive elements found." << endl;

    CondenseMatrix(A, rows, cols);

    cout << "\nCondensed Matrix:\n";
    PrintMatrix(A, rows, cols);

    FreeMatrixRows(A, rows);
    delete[] A;

    return 0;
}
#endif

void CreateMatrix(int** a, int rows, int cols, int Low, int High, int i, int j)
{
    if (i >= rows) return;
    a[i][j] = Low + rand() % (High - Low + 1);
    if (j < cols - 1)
        CreateMatrix(a, rows, cols, Low, High, i, j + 1);
    else
        CreateMatrix(a, rows, cols, Low, High, i + 1, 0);
}

void PrintMatrix(int** a, int rows, int cols, int i, int j)
{
    if (rows == 0 || cols == 0) {
        cout << "Matrix is empty." << endl;
        return;
    }
    if (i >= rows) return;
    cout << setw(4) << a[i][j];
    if (j < cols - 1)
        PrintMatrix(a, rows, cols, i, j + 1);
    else {
        cout << endl;
        PrintMatrix(a, rows, cols, i + 1, 0);
    }
}

bool RowHasPositive(int** a, int cols, int row, int j)
{
    if (j >= cols) return false;
    if (a[row][j] > 0) return true;
    return RowHasPositive(a, cols, row, j + 1);
}

int FindFirstRowWithPositive(int** a, int rows, int cols, int i)
{
    if (i >= rows) return -1;
    if (RowHasPositive(a, cols, i)) return i;
    return FindFirstRowWithPositive(a, rows, cols, i + 1);
}

bool IsRowAllZero(int** a, int cols, int row, int j)
{
    if (j >= cols) return true;
    if (a[row][j] != 0) return false;
    return IsRowAllZero(a, cols, row, j + 1);
}

bool IsColAllZero(int** a, int rows, int col, int i)
{
    if (i >= rows) return true;
    if (a[i][col] != 0) return false;
    return IsColAllZero(a, rows, col, i + 1);
}

void CheckRowsToKeep(int** a, int rows, int cols, bool* keepRow, int& newRows, int i)
{
    if (i >= rows) return;
    bool allZero = IsRowAllZero(a, cols, i);
    keepRow[i] = !allZero;
    if (!allZero) newRows++;
    CheckRowsToKeep(a, rows, cols, keepRow, newRows, i + 1);
}

void CheckColsToKeep(int** a, int rows, int cols, bool* keepCol, int& newCols, int j)
{
    if (j >= cols) return;
    bool allZero = IsColAllZero(a, rows, j);
    keepCol[j] = !allZero;
    if (!allZero) newCols++;
    CheckColsToKeep(a, rows, cols, keepCol, newCols, j + 1);
}

void FillCondensedMatrix(int** a, int** newA, int rows, int cols, bool* keepRow, bool* keepCol, int i, int j, int newI, int newJ)
{
    if (i >= rows) return;

    if (keepRow[i]) {
        if (j < cols) {
            if (keepCol[j]) {
                newA[newI][newJ] = a[i][j];
                FillCondensedMatrix(a, newA, rows, cols, keepRow, keepCol, i, j + 1, newI, newJ + 1);
            }
            else {
                FillCondensedMatrix(a, newA, rows, cols, keepRow, keepCol, i, j + 1, newI, newJ);
            }
        }
        else {
            FillCondensedMatrix(a, newA, rows, cols, keepRow, keepCol, i + 1, 0, newI + 1, 0);
        }
    }
    else {
        FillCondensedMatrix(a, newA, rows, cols, keepRow, keepCol, i + 1, 0, newI, 0);
    }
}

void FreeMatrixRows(int** a, int rows, int i)
{
    if (i >= rows) return;
    delete[] a[i];
    FreeMatrixRows(a, rows, i + 1);
}

void CondenseMatrix(int**& a, int& rows, int& cols)
{
    bool* keepRow = new bool[rows];
    bool* keepCol = new bool[cols];
    int newRows = 0;
    int newCols = 0;

    CheckRowsToKeep(a, rows, cols, keepRow, newRows);
    CheckColsToKeep(a, rows, cols, keepCol, newCols);

    if (newRows == rows && newCols == cols) {
        delete[] keepRow;
        delete[] keepCol;
        return;
    }

    int** newA = nullptr;
    if (newRows > 0 && newCols > 0) {
        newA = new int* [newRows];
        for (int i = 0; i < newRows; i++) 
            newA[i] = new int[newCols];

        FillCondensedMatrix(a, newA, rows, cols, keepRow, keepCol);
    }

    FreeMatrixRows(a, rows);
    delete[] a;

    a = newA;
    rows = newRows;
    cols = newCols;

    delete[] keepRow;
    delete[] keepCol;
}