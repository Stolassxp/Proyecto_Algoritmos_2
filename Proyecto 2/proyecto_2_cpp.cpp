#include <iostream>
#include <vector>
#include <string>
#include <cstdlib>   // rand()
#include <ctime>     // time()
#include <cctype>    // tolower
#include <algorithm> // sort
using namespace std;

vector< vector<int> > crearMatriz(int n, int m, bool manual) {
    vector< vector<int> > A(n, vector<int>(m));
    if (manual) {
        cout << "Introduce los valores:\n";
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                cout << "[" << i << "," << j << "]: ";
                cin >> A[i][j];
            }
        }
    } else {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                A[i][j] = rand() % 100; 
            }
        }
    }
    return A;
}

void imprimirMatriz(vector< vector<int> > A) {
    for (int i = 0; i < A.size(); i++) {
        for (int j = 0; j < A[i].size(); j++) {
            cout << A[i][j] << " ";
        }
        cout << "\n";
    }
}

vector< vector<int> > sumarMatrices(vector< vector<int> > A, vector< vector<int> > B) {
    int n = A.size(), m = A[0].size();
    vector< vector<int> > C(n, vector<int>(m));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            C[i][j] = A[i][j] + B[i][j];
        }
    }
    return C;
}

vector< vector<int> > transpuesta(vector< vector<int> > A) {
    int n = A.size(), m = A[0].size();
    vector< vector<int> > T(m, vector<int>(n));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            T[j][i] = A[i][j];
        }
    }
    return T;
}

vector< vector<int> > multiplicarMatrices(vector< vector<int> > A, vector< vector<int> > B) {
    int n = A.size(), p = A[0].size();
    int p2 = B.size(), m = B[0].size();
    if (p != p2) {
        cout << "Dimensiones incompatibles.\n";
        return vector< vector<int> >();
    }
    vector< vector<int> > C(n, vector<int>(m, 0));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            for (int k = 0; k < p; k++) {
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }
    return C;
}

void buscarNumero(vector< vector<int> > A, int val) {
    bool encontrado = false;
    for (int i = 0; i < A.size(); i++) {
        for (int j = 0; j < A[i].size(); j++) {
            if (A[i][j] == val) {
                cout << "Encontrado en (" << i << "," << j << ")\n";
                encontrado = true;
            }
        }
    }
    if (!encontrado) cout << "No encontrado.\n";
}

int contarPalabras(string s) {
    int count = 0;
    bool enPalabra = false;
    for (int i = 0; i < s.size(); i++) {
        if (isspace(s[i])) {
            enPalabra = false;
        } else {
            if (!enPalabra) {
                count++;
                enPalabra = true;
            }
        }
    }
    return count;
}

string ordenarLetras(string s) {
    string cleaned;
    for (int i = 0; i < s.size(); i++) {
        if (s[i] != ' ') cleaned += s[i];
    }
    sort(cleaned.begin(), cleaned.end());
    return cleaned;
}

bool contieneSubcadena(string s, string sub) {
 for (int i = 0; i < s.size(); i++) s[i] = tolower(s[i]);
    for (int i = 0; i < sub.size(); i++) sub[i] = tolower(sub[i]);
    return s.find(sub) != string::npos;
}

bool esPalindromo(string s) {
    string norm;
    for (int i = 0; i < s.size(); i++) {
        if (s[i] != ' ') norm += tolower(s[i]);
    }
    string rev = norm;
    reverse(rev.begin(), rev.end());
    return norm == rev;
}
int main() {
    srand(time(0)); 
    int opcion;
    do {
        cout << "\n MENU \n";
        cout << "1 Suma de matrices\n";
        cout << "2 Transpuesta de una matriz\n";
        cout << "3 Multiplicacion de matrices\n";
        cout << "4 Buscar un numero en matriz\n";
        cout << "5 Contar palabras en cadena\n";
        cout << "6 Ordenar letras de una cadena\n";
        cout << "7 Detectar subcadena\n";
        cout << "8 Verificar palindromo\n";
        cout << "0 Salir\n";
        cout << "Elige 1 opcion: ";
        cin >> opcion;
        cin.ignore(); // limpiar buffer

        if (opcion == 1) {
            int n,m; cout << "Filas: "; cin >> n; cout << "Columnas: "; cin >> m;
            cout << "Matriz A:\n"; vector< vector<int> > A = crearMatriz(n,m,true);
            cout << "Matriz B:\n"; vector< vector<int> > B = crearMatriz(n,m,true);
            cout << "A + B:\n"; imprimirMatriz(sumarMatrices(A,B));
        }
        else if (opcion == 2) {
            int n,m; cout << "Filas: "; cin >> n; cout << "Columnas: "; cin >> m;
            vector< vector<int> > A = crearMatriz(n,m,true);
            cout << "Transpuesta:\n"; imprimirMatriz(transpuesta(A));
        }
        else if (opcion == 3) {
            int n,p,m;
            cout << "Matriz A (n x p)\n";
            cout << "Filas: "; cin >> n; cout << "Columnas: "; cin >> p;
            vector< vector<int> > A = crearMatriz(n,p,true);
            cout << "Matriz B (p x m)\n";
            cout << "Filas: "; cin >> p; cout << "Columnas: "; cin >> m;
            vector< vector<int> > B = crearMatriz(p,m,true);
            vector< vector<int> > C = multiplicarMatrices(A,B);
            if (!C.empty()) { cout << "A*B:\n"; imprimirMatriz(C); }
        }
        else if (opcion == 4) {
            int n,m; cout << "Filas: "; cin >> n; cout << "Columnas: "; cin >> m;
            vector< vector<int> > A = crearMatriz(n,m,true);
            int val; cout << "Valor a buscar: "; cin >> val;
            buscarNumero(A,val);
        }
        else if (opcion == 5) {
            string s; cout << "Introduce cadena: ";
            getline(cin,s);
            cout << "Palabras: " << contarPalabras(s) << "\n";
        }
        else if (opcion == 6) {
            string s; cout << "Introduce cadena: ";
            getline(cin,s);
            cout << "Ordenada: " << ordenarLetras(s) << "\n";
        }
        else if (opcion == 7) {
            string s, sub;
            cout << "Cadena: "; getline(cin,s);
            cout << "Subcadena: "; getline(cin,sub);
            cout << (contieneSubcadena(s,sub) ? "Si esta\n" : "No esta\n");
        }
        else if (opcion == 8) {
            string s; cout << "Introduce cadena: "; getline(cin,s);
            cout << (esPalindromo(s) ? "Es palindromo\n" : "No es palindromo\n");
        }

    } while (opcion != 0);

    return 0;
}
