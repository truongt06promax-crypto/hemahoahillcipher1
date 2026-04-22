#include <iostream>
#include <string>
using namespace std;

#define MOD 26

int mod(int x) {
    return (x % MOD + MOD) % MOD;
}

int modInverse(int a) {
    a = mod(a);
    for (int x = 1; x < MOD; x++)
        if ((a * x) % MOD == 1)
            return x;
    return -1;
}

string normalize(string s) {
    string res = "";
	for (int i = 0; i < s.length(); i++) {
    char c = s[i];
    if (isalpha(c)) res += toupper(c);
}
    return res;
}

int charToNum(char c) { return c - 'A'; }
char numToChar(int n) { return char(n + 'A'); }

// ===== NHÂN MA TR?N =====
void multiply(int key[][3], int vec[], int res[], int n) {
    for (int i = 0; i < n; i++) {
        res[i] = 0;
        for (int j = 0; j < n; j++)
            res[i] += key[i][j] * vec[j];
        res[i] = mod(res[i]);
    }
}

// ===== Ð?NH TH?C =====
int det2x2(int a[][3]) {
    return mod(a[0][0]*a[1][1] - a[0][1]*a[1][0]);
}

int det3x3(int a[][3]) {
    int det =
        a[0][0]*(a[1][1]*a[2][2] - a[1][2]*a[2][1]) -
        a[0][1]*(a[1][0]*a[2][2] - a[1][2]*a[2][0]) +
        a[0][2]*(a[1][0]*a[2][1] - a[1][1]*a[2][0]);
    return mod(det);
}

// ===== NGH?CH Ð?O 2x2 =====
bool inverse2x2(int a[][3], int inv[][3]) {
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
bool inverse3x3(int a[][3], int inv[][3]) {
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

    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            inv[i][j] = mod(cof[j][i] * invDet);

    return true;
}

// ===== M? HÓA =====
string encrypt(string text, int key[][3], int n) {
    text = normalize(text);

    while (text.length() % n != 0)
        text += 'X';

    string result = "";

    for (int i = 0; i < text.length(); i += n) {
        int vec[3], res[3];

        for (int j = 0; j < n; j++)
            vec[j] = charToNum(text[i + j]);

        multiply(key, vec, res, n);

        for (int j = 0; j < n; j++)
            result += numToChar(res[j]);
    }

    return result;
}

// ===== GI?I M? =====
string decrypt(string text, int key[][3], int n) {
    int inv[3][3];

    bool ok = (n == 2) ? inverse2x2(key, inv)
                       : inverse3x3(key, inv);

    if (!ok) return "Key khong nghich dao!";

    string result = "";

    for (int i = 0; i < text.length(); i += n) {
        int vec[3], res[3];

        for (int j = 0; j < n; j++)
            vec[j] = charToNum(text[i + j]);

        multiply(inv, vec, res, n);

        for (int j = 0; j < n; j++)
            result += numToChar(res[j]);
    }

    return result;
}

// ===== MAIN =====
int main() {
    int n;
    cout << "Nhap kich thuoc (2 hoac 3): ";
    cin >> n;

    int key[3][3];

    cout << "Nhap ma tran khoa:\n";
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            cin >> key[i][j];

    cin.ignore();

    string text;
    cout << "Nhap chuoi: ";
    getline(cin, text);

    string cipher = encrypt(text, key, n);
    cout << "Ma hoa: " << cipher << endl;

    string plain = decrypt(cipher, key, n);
    cout << "Giai ma: " << plain << endl;

    return 0;
}
