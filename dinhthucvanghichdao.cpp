#include <iostream>
using namespace std;

#define MOD 26

// ===== MOD DÝÕNG =====
int mod(int x) {
    return (x % MOD + MOD) % MOD;
}

// ===== GCD =====
int gcd(int a, int b) {
    return b == 0 ? a : gcd(b, a % b);
}

// ===== NGH?CH Ð?O MOD =====
int modInverse(int a) {
    a = mod(a);
    for (int x = 1; x < MOD; x++) {
        if ((a * x) % MOD == 1)
            return x;
    }
    return -1;
}

// ===== Ð?NH TH?C 2x2 =====
int det2x2(int a[2][2]) {
    return mod(a[0][0]*a[1][1] - a[0][1]*a[1][0]);
}

// ===== Ð?NH TH?C 3x3 =====
int det3x3(int a[3][3]) {
    int det =
        a[0][0]*(a[1][1]*a[2][2] - a[1][2]*a[2][1]) -
        a[0][1]*(a[1][0]*a[2][2] - a[1][2]*a[2][0]) +
        a[0][2]*(a[1][0]*a[2][1] - a[1][1]*a[2][0]);

    return mod(det);
}

// ===== NGH?CH Ð?O 2x2 =====
bool inverse2x2(int a[2][2], int inv[2][2]) {
    int det = det2x2(a);
    int invDet = modInverse(det);

    if (invDet == -1) return false;

    inv[0][0] = mod( a[1][1] * invDet);
    inv[0][1] = mod(-a[0][1] * invDet);
    inv[1][0] = mod(-a[1][0] * invDet);
    inv[1][1] = mod( a[0][0] * invDet);

    return true;
}

// ===== NGH?CH Ð?O 3x3 =====
bool inverse3x3(int a[3][3], int inv[3][3]) {
    int det = det3x3(a);
    int invDet = modInverse(det);

    if (invDet == -1) return false;

    int cof[3][3];

    cof[0][0] =  (a[1][1]*a[2][2] - a[1][2]*a[2][1]);
    cof[0][1] = -(a[1][0]*a[2][2] - a[1][2]*a[2][0]);
    cof[0][2] =  (a[1][0]*a[2][1] - a[1][1]*a[2][0]);

    cof[1][0] = -(a[0][1]*a[2][2] - a[0][2]*a[2][1]);
    cof[1][1] =  (a[0][0]*a[2][2] - a[0][2]*a[2][0]);
    cof[1][2] = -(a[0][0]*a[2][1] - a[0][1]*a[2][0]);

    cof[2][0] =  (a[0][1]*a[1][2] - a[0][2]*a[1][1]);
    cof[2][1] = -(a[0][0]*a[1][2] - a[0][2]*a[1][0]);
    cof[2][2] =  (a[0][0]*a[1][1] - a[0][1]*a[1][0]);

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            inv[i][j] = mod(cof[j][i] * invDet);
        }
    }

    return true;
}

// ===== IN MA TR?N =====
void printMatrix(int a[3][3], int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++)
            cout << a[i][j] << "\t";
        cout << endl;
    }
}

// ===== MAIN =====
int main() {
    int n;
    cout << "Nhap kich thuoc ma tran (2 hoac 3): ";
    cin >> n;

    if (n != 2 && n != 3) {
        cout << "Chi ho tro 2x2 hoac 3x3!\n";
        return 0;
    }

    int a[3][3];

    cout << "Nhap ma tran:\n";
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            cin >> a[i][j];
        }
    }

    cout << "\nMa tran vua nhap:\n";
    printMatrix(a, n);

    int det = (n == 2) ? det2x2((int(*)[2])a) : det3x3(a);

    cout << "\nDinh thuc = " << det << endl;

    if (gcd(det, 26) != 1) {
        cout << "Ma tran KHONG kha nghich trong mod 26!\n";
        return 0;
    }

    int inv[3][3];

    bool ok = (n == 2) ? inverse2x2((int(*)[2])a, (int(*)[2])inv)
                       : inverse3x3(a, inv);

    if (ok) {
        cout << "\nMa tran nghich dao:\n";
        printMatrix(inv, n);
    } else {
        cout << "Khong tim duoc nghich dao!\n";
    }

    return 0;
}
