#include <iostream>
#include <vector>
using namespace std;

using Matrix = vector<vector<long long>>;

Matrix block(const Matrix& matrix, int row, int column, int size) {
    Matrix result(size, vector<long long>(size));
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            result[i][j] = matrix[row + i][column + j];
        }
    }
    return result;
}

// Use sign = 1 for addition and sign = -1 for subtraction.
Matrix add(const Matrix& a, const Matrix& b, int sign = 1) {
    int size = static_cast<int>(a.size());
    Matrix result(size, vector<long long>(size));
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            result[i][j] = a[i][j] + sign * b[i][j];
        }
    }
    return result;
}

Matrix strassen(const Matrix& a, const Matrix& b) {
    int size = static_cast<int>(a.size());
    Matrix result(size, vector<long long>(size));
    if (size == 1) {
        result[0][0] = a[0][0] * b[0][0];
        return result;
    }

    int half = size / 2;
    Matrix a11 = block(a, 0, 0, half);
    Matrix a12 = block(a, 0, half, half);
    Matrix a21 = block(a, half, 0, half);
    Matrix a22 = block(a, half, half, half);
    Matrix b11 = block(b, 0, 0, half);
    Matrix b12 = block(b, 0, half, half);
    Matrix b21 = block(b, half, 0, half);
    Matrix b22 = block(b, half, half, half);

    // Seven recursive products give the four result blocks.
    Matrix m1 = strassen(add(a11, a22), add(b11, b22));
    Matrix m2 = strassen(add(a21, a22), b11);
    Matrix m3 = strassen(a11, add(b12, b22, -1));
    Matrix m4 = strassen(a22, add(b21, b11, -1));
    Matrix m5 = strassen(add(a11, a12), b22);
    Matrix m6 = strassen(add(a21, a11, -1), add(b11, b12));
    Matrix m7 = strassen(add(a12, a22, -1), add(b21, b22));

    for (int i = 0; i < half; i++) {
        for (int j = 0; j < half; j++) {
            result[i][j] = m1[i][j] + m4[i][j] - m5[i][j] + m7[i][j];
            result[i][j + half] = m3[i][j] + m5[i][j];
            result[i + half][j] = m2[i][j] + m4[i][j];
            result[i + half][j + half] = m1[i][j] - m2[i][j] + m3[i][j] + m6[i][j];
        }
    }
    return result;
}

bool readMatrix(Matrix& matrix, int order) {
    for (int i = 0; i < order; i++) {
        for (int j = 0; j < order; j++) {
            if (!(cin >> matrix[i][j])) {
                return false;
            }
        }
    }
    return true;
}

int main() {
    int order;
    cout << "Enter the order of both square matrices: ";
    if (!(cin >> order) || order <= 0) {
        cerr << "Enter a positive matrix order.\n";
        return 1;
    }

    // Pad both matrices with zeros to a power of two.
    int size = 1;
    while (size < order) {
        size *= 2;
    }
    Matrix a(size, vector<long long>(size, 0));
    Matrix b(size, vector<long long>(size, 0));
    cout << "Enter the first matrix row by row:\n";
    if (!readMatrix(a, order)) {
        cerr << "Invalid matrix entry.\n";
        return 1;
    }
    cout << "Enter the second matrix row by row:\n";
    if (!readMatrix(b, order)) {
        cerr << "Invalid matrix entry.\n";
        return 1;
    }

    Matrix result = strassen(a, b);
    cout << "Product matrix:\n";
    for (int i = 0; i < order; i++) {
        for (int j = 0; j < order; j++) {
            cout << result[i][j] << ' ';
        }
        cout << '\n';
    }
}
