#include <iostream>
using namespace std;

struct MatrixNode {
    int row, col, value;
    MatrixNode *right;
    MatrixNode *down;

    MatrixNode(int r = 0, int c = 0, int v = 0)
        : row(r), col(c), value(v), right(nullptr), down(nullptr) {}
};

class Matrix {
private:
    MatrixNode* headnode;
    int rows, cols;
    MatrixNode** rowHeads;
    MatrixNode** colHeads;
    static MatrixNode* av;

    static MatrixNode* GetNode(int r = 0, int c = 0, int v = 0) {
        MatrixNode* node;
        if (av) {
            node = av;
            av = av->right;
            node->row = r;
            node->col = c;
            node->value = v;
            node->right = nullptr;
            node->down = nullptr;
        } else {
            node = new MatrixNode(r, c, v);
        }
        return node;
    }

    static void RetNode(MatrixNode* node) {
        node->right = av;
        node->down = nullptr;
        av = node;
    }

    void BuildEmpty(int r, int c) {
        rows = r;
        cols = c;
        headnode = GetNode(r, c, 0);

        rowHeads = (r > 0) ? new MatrixNode*[r] : nullptr;
        colHeads = (c > 0) ? new MatrixNode*[c] : nullptr;

        for (int i = 0; i < r; i++) {
            rowHeads[i] = GetNode(-1, -1, 0);
            rowHeads[i]->right = rowHeads[i];
        }
        for (int j = 0; j < c; j++) {
            colHeads[j] = GetNode(-1, -1, 0);
            colHeads[j]->down = colHeads[j];
        }
        headnode->right = (r > 0) ? rowHeads[0] : headnode;
        headnode->down  = (c > 0) ? colHeads[0] : headnode;
    }

    void InsertNode(int r, int c, int v) {
        if (v == 0) return;
        MatrixNode* newNode = GetNode(r, c, v);

        MatrixNode* rh = rowHeads[r];
        MatrixNode* curr = rh;
        while (curr->right != rh && curr->right->col < c) {
            curr = curr->right;
        }
        newNode->right = curr->right;
        curr->right = newNode;

        MatrixNode* ch = colHeads[c];
        curr = ch;
        while (curr->down != ch && curr->down->row < r) {
            curr = curr->down;
        }
        newNode->down = curr->down;
        curr->down = newNode;

        headnode->value++;
    }

    void Clear() {
        if (!headnode) return;
        for (int i = 0; i < rows; i++) {
            MatrixNode* rh = rowHeads[i];
            MatrixNode* curr = rh->right;
            while (curr != rh) {
                MatrixNode* next = curr->right;
                RetNode(curr);
                curr = next;
            }
            RetNode(rh);
        }
        for (int j = 0; j < cols; j++) {
            RetNode(colHeads[j]);
        }
        RetNode(headnode);

        delete[] rowHeads;
        delete[] colHeads;
        rowHeads = nullptr;
        colHeads = nullptr;
        headnode = nullptr;
        rows = cols = 0;
    }

    void CopyFrom(const Matrix& a) {
        BuildEmpty(a.rows, a.cols);
        for (int i = 0; i < a.rows; i++) {
            MatrixNode* rh = a.rowHeads[i];
            for (MatrixNode* curr = rh->right; curr != rh; curr = curr->right) {
                InsertNode(curr->row, curr->col, curr->value);
            }
        }
    }

public:
    Matrix() : headnode(nullptr), rows(0), cols(0), rowHeads(nullptr), colHeads(nullptr) {}

    Matrix(const Matrix& a)
        : headnode(nullptr), rows(0), cols(0), rowHeads(nullptr), colHeads(nullptr) {
        if (a.headnode) CopyFrom(a);
    }

    const Matrix& operator=(const Matrix& a) {
        if (this == &a) return *this;
        Clear();
        if (a.headnode) CopyFrom(a);
        return *this;
    }

    ~Matrix() {
        Clear();
    }

    friend istream& operator>>(istream& is, Matrix& m) {
        int r, c, numTerms;
        if (!(is >> r >> c >> numTerms)) return is;
        m.Clear();
        m.BuildEmpty(r, c);
        for (int i = 0; i < numTerms; i++) {
            int tr, tc, tv;
            is >> tr >> tc >> tv;
            if (tr >= 0 && tr < r && tc >= 0 && tc < c && tv != 0) {
                m.InsertNode(tr, tc, tv);
            }
        }
        return is;
    }

    friend ostream& operator<<(ostream& os, const Matrix& m) {
        if (!m.headnode) {
            os << "(Empty Matrix)\n";
            return os;
        }
        os << "Matrix " << m.rows << " x " << m.cols
           << " (nonzero terms: " << m.headnode->value << ")\n";
        for (int i = 0; i < m.rows; i++) {
            MatrixNode* rh = m.rowHeads[i];
            for (MatrixNode* curr = rh->right; curr != rh; curr = curr->right) {
                os << "(" << curr->row << ", " << curr->col << ", " << curr->value << ")\n";
            }
        }
        return os;
    }

    Matrix operator+(const Matrix& b) const {
        if (rows != b.rows || cols != b.cols) {
            cout << "Error: Matrix dimensions do not match for addition.\n";
            return Matrix();
        }
        Matrix result;
        result.BuildEmpty(rows, cols);
        for (int i = 0; i < rows; i++) {
            MatrixNode* pa = rowHeads[i]->right;
            MatrixNode* pb = b.rowHeads[i]->right;
            while (pa != rowHeads[i] && pb != b.rowHeads[i]) {
                if (pa->col < pb->col) {
                    result.InsertNode(i, pa->col, pa->value);
                    pa = pa->right;
                } else if (pa->col > pb->col) {
                    result.InsertNode(i, pb->col, pb->value);
                    pb = pb->right;
                } else {
                    int sum = pa->value + pb->value;
                    if (sum != 0) result.InsertNode(i, pa->col, sum);
                    pa = pa->right;
                    pb = pb->right;
                }
            }
            while (pa != rowHeads[i]) {
                result.InsertNode(i, pa->col, pa->value);
                pa = pa->right;
            }
            while (pb != b.rowHeads[i]) {
                result.InsertNode(i, pb->col, pb->value);
                pb = pb->right;
            }
        }
        return result;
    }

    Matrix operator-(const Matrix& b) const {
        if (rows != b.rows || cols != b.cols) {
            cout << "Error: Matrix dimensions do not match for subtraction.\n";
            return Matrix();
        }
        Matrix result;
        result.BuildEmpty(rows, cols);
        for (int i = 0; i < rows; i++) {
            MatrixNode* pa = rowHeads[i]->right;
            MatrixNode* pb = b.rowHeads[i]->right;
            while (pa != rowHeads[i] && pb != b.rowHeads[i]) {
                if (pa->col < pb->col) {
                    result.InsertNode(i, pa->col, pa->value);
                    pa = pa->right;
                } else if (pa->col > pb->col) {
                    result.InsertNode(i, pb->col, -pb->value);
                    pb = pb->right;
                } else {
                    int diff = pa->value - pb->value;
                    if (diff != 0) result.InsertNode(i, pa->col, diff);
                    pa = pa->right;
                    pb = pb->right;
                }
            }
            while (pa != rowHeads[i]) {
                result.InsertNode(i, pa->col, pa->value);
                pa = pa->right;
            }
            while (pb != b.rowHeads[i]) {
                result.InsertNode(i, pb->col, -pb->value);
                pb = pb->right;
            }
        }
        return result;
    }

    Matrix operator*(const Matrix& b) const {
        if (cols != b.rows) {
            cout << "Error: Matrix dimensions do not match for multiplication.\n";
            return Matrix();
        }
        Matrix result;
        result.BuildEmpty(rows, b.cols);
        for (int i = 0; i < rows; i++) {
            if (rowHeads[i]->right == rowHeads[i]) continue;
            for (int j = 0; j < b.cols; j++) {
                if (b.colHeads[j]->down == b.colHeads[j]) continue;
                int sum = 0;
                MatrixNode* pa = rowHeads[i]->right;
                MatrixNode* pb = b.colHeads[j]->down;
                while (pa != rowHeads[i] && pb != b.colHeads[j]) {
                    if (pa->col < pb->row) {
                        pa = pa->right;
                    } else if (pa->col > pb->row) {
                        pb = pb->down;
                    } else {
                        sum += pa->value * pb->value;
                        pa = pa->right;
                        pb = pb->down;
                    }
                }
                if (sum != 0) result.InsertNode(i, j, sum);
            }
        }
        return result;
    }

    Matrix Transpose() const {
        Matrix result;
        result.BuildEmpty(cols, rows);
        for (int i = 0; i < rows; i++) {
            MatrixNode* rh = rowHeads[i];
            for (MatrixNode* curr = rh->right; curr != rh; curr = curr->right) {
                result.InsertNode(curr->col, curr->row, curr->value);
            }
        }
        return result;
    }
};

MatrixNode* Matrix::av = nullptr;

int main() {
    Matrix A;
    cin >> A;

    cout << "\n[A]\n" << A;

    Matrix C(A);
    Matrix D;
    D = A;
    cout << "\n[C = Copy of A]\n" << C;
    cout << "\n[D = Assigned from A]\n" << D;

    Matrix At = A.Transpose();
    cout << "\n[A^T (Transpose)]\n" << At;

    cout << "\n[A + A]\n" << (A + A);
    cout << "\n[A - A]\n" << (A - A);

    Matrix Prod = A * At;
    cout << "\n[A * A^T]\n" << Prod;

    return 0;
}
