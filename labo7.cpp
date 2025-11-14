#include <iostream>
#include <fstream>
#include <vector>
#include <string>
using namespace std;

/* ======================== Declaraciones pedidas ======================== */
bool leerArchivo(const string& ruta, vector<int>& numeros);
void clasificarNumeros(const vector<int>& numeros,
                       const string& rutaPares,
                       const string& rutaImpares);
void ordenarArchivo(const string& ruta);
void mostrarArchivo(const string& ruta, const string& titulo);
/* ===================================================================== */

/* ---- Helpers internos (burbuja y utilidades simples) ---- */
static void burbujaAsc(vector<int>& v) {
    if (v.empty()) return;
    bool huboCambios;
    do {
        huboCambios = false;
        for (size_t i = 0; i + 1 < v.size(); ++i) {
            if (v[i] > v[i+1]) {
                int tmp = v[i];
                v[i] = v[i+1];
                v[i+1] = tmp;
                huboCambios = true;
            }
        }
    } while (huboCambios);
}

static bool existeArchivo(const string& ruta) {
    ifstream f(ruta);
    return f.good();
}

static void crearEjemploDatos(const string& ruta) {
    ofstream out(ruta);
    // ejemplo simple (puedes editarlo): separados por espacios o saltos de línea
    out << "8 5 2 9 12 11 4 3 6 10 7 1\n";
    out.close();
}

/* ========================== Implementaciones ========================== */

bool leerArchivo(const string& ruta, vector<int>& numeros) {
    numeros.clear();
    ifstream in(ruta);
    if (!in) return false;

    int x;
    while (in >> x) {
        numeros.push_back(x);
    }
    return true;
}

void clasificarNumeros(const vector<int>& numeros,
                       const string& rutaPares,
                       const string& rutaImpares)
{
    ofstream outP(rutaPares);
    ofstream outI(rutaImpares);

    for (int x : numeros) {
        if (x % 2 == 0) outP << x << " ";
        else            outI << x << " ";
    }
    outP << "\n";
    outI << "\n";
}

void ordenarArchivo(const string& ruta) {
    vector<int> v;
    if (!leerArchivo(ruta, v)) {
        cout << "[!] No se pudo abrir " << ruta << "\n";
        return;
    }
    burbujaAsc(v);

    ofstream out(ruta);
    for (size_t i = 0; i < v.size(); ++i) {
        out << v[i] << (i + 1 < v.size() ? ' ' : '\n');
    }
}

void mostrarArchivo(const string& ruta, const string& titulo) {
    ifstream in(ruta);
    if (!in) {
        cout << "[!] No se pudo abrir " << ruta << "\n";
        return;
    }
    cout << "== " << titulo << " (" << ruta << ") ==\n";
    string linea;
    bool vacio = true;
    while (getline(in, linea)) {
        if (!linea.empty()) vacio = false;
        cout << linea << "\n";
    }
    if (vacio) cout << "(vacio)\n";
    cout << "\n";
}

/* ================================ MAIN ================================ */
int main() {
    const string RUTA_DATOS   = "datos.txt";
    const string RUTA_PARES   = "pares.txt";
    const string RUTA_IMPARES = "impares.txt";

    if (!existeArchivo(RUTA_DATOS)) {
        cout << "[!] No existe " << RUTA_DATOS << ".\n";
        cout << "¿Deseas crear un archivo de ejemplo? (s/n): ";
        char r; cin >> r;
        cin.ignore(10000, '\n');
        if (r == 's' || r == 'S') {
            crearEjemploDatos(RUTA_DATOS);
            cout << "Creado " << RUTA_DATOS << " con datos de ejemplo.\n\n";
        } else {
            cout << "Crea " << RUTA_DATOS << " con enteros separados por espacios/saltos de linea y vuelve a ejecutar.\n";
            return 0;
        }
    }

    int opcion;
    do {
        cout << "===== MENU =====\n";
        cout << "1) Clasificar numeros (pares/impares)\n";
        cout << "2) Ordenar archivos (burbuja) y mostrar antes/despues\n";
        cout << "3) Ver resultados actuales (datos/pares/impares)\n";
        cout << "0) Salir\n";
        cout << "Opcion: ";
        if (!(cin >> opcion)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Entrada invalida.\n\n";
            continue;
        }
        cin.ignore(10000, '\n');

        if (opcion == 1) {
            vector<int> nums;
            if (!leerArchivo(RUTA_DATOS, nums)) {
                cout << "[!] No se pudo leer " << RUTA_DATOS << "\n\n";
                continue;
            }
            clasificarNumeros(nums, RUTA_PARES, RUTA_IMPARES);
            cout << "Clasificacion completada -> " << RUTA_PARES << " y " << RUTA_IMPARES << "\n\n";
        }
        else if (opcion == 2) {
            cout << "--- ANTES de ordenar ---\n";
            mostrarArchivo(RUTA_PARES,   "Pares (antes)");
            mostrarArchivo(RUTA_IMPARES, "Impares (antes)");

            ordenarArchivo(RUTA_PARES);
            ordenarArchivo(RUTA_IMPARES);

            cout << "--- DESPUES de ordenar (burbuja) ---\n";
            mostrarArchivo(RUTA_PARES,   "Pares (despues)");
            mostrarArchivo(RUTA_IMPARES, "Impares (despues)");
        }
        else if (opcion == 3) {
            mostrarArchivo(RUTA_DATOS,   "Datos originales");
            mostrarArchivo(RUTA_PARES,   "Pares");
            mostrarArchivo(RUTA_IMPARES, "Impares");
        }
        else if (opcion == 0) {
            cout << "Saliendo...\n";
        }
        else {
            cout << "Opcion invalida.\n\n";
        }

    } while (opcion != 0);

    return 0;
}
