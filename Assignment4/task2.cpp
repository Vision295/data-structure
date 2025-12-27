#include <iostream>

using namespace std;

struct Matrix {
    int N;
    int ** matrix;

    Matrix(int n) : N(n), matrix(nullptr) {
        matrix = new int*[N];
        for (int i = 0; i < N; i++) {
            matrix[i] = new int[N];
            for (int j = 0; j < N; j++) {
                matrix[i][j] = 0; 
            }
        }
    };

    Matrix sum(Matrix B) {
        if (N != B.N) throw;
        for (int i = 0; i < B.N; i++) {
            for (int j = 0; j < N; j++) {
                B.matrix[i][j] = B.matrix[i][j] || matrix[i][j];
            }
        }
        return B;
    }

    Matrix prod(Matrix B) {
        if (N != B.N) throw;
        for (int i = 0; i < B.N; i++) {
            for (int j = 0; j < N; j++) {
                for (int k = 0; k < N; k++) {
                    B.matrix[i][j] += matrix[i][k] * matrix[k][j];
                }
            }
        }
        return B;
    }

    void print() {
        cout << endl;
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) { 
                cout << matrix[i][j] << " ";
            }
            cout << endl;
        }
    }

};

int main() {
    int N, M;
    cin >> N >> M;

    Matrix A(N);
    Matrix B(N);
    Matrix Omega(N);

    for (int i = 0; i < M; i++) {
        int s, d;
        cin >> s >> d;
        A.matrix[s - 1][d - 1] = 1;
        B.matrix[s - 1][d - 1] = 1;
    }

    for (int i = 0; i < N; i++) {
        Omega = Omega.sum(B);
        B = B.prod(A);
    }
    Omega = Omega.sum(B);


    int nb_student = 0;
    int count;
    for (int i = 0; i < N; i++) {
        count = 0;
        for (int j = 0; j < N; j++) {
            if (Omega.matrix[i][j] || Omega.matrix[j][i])
                count++;
        }
        nb_student += count >= N - 1;
    }

    cout << nb_student;

    return 0;
}