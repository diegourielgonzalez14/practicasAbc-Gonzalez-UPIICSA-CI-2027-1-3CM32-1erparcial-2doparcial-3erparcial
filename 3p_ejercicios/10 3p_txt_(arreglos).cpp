
#include <iostream>
#include <fstream>

using namespace std;

class ArchivoArreglo {
private:
    int n;
    float calificaciones[100];

public:

    void capturar() {
        cout << "Cantidad de calificaciones: ";
        cin >> n;

        while (n < 1 || n > 100) {
            cout << "Cantidad invalida. Ingresa otra: ";
            cin >> n;
        }

        for (int i = 0; i < n; i++) {
            cout << "Calificacion " << i + 1 << ": ";
            cin >> calificaciones[i];
        }
    }

    void escribir() {
        ofstream archivo("calificaciones.txt");

        if (archivo.is_open()) {
            archivo << n << endl;

            for (int i = 0; i < n; i++) {
                archivo << calificaciones[i] << endl;
            }

            archivo.close();

            cout << "\nArreglo guardado correctamente.\n";
        }
        else {
            cout << "Error al crear el archivo.\n";
        }
    }

    void leer() {
        ifstream archivo("calificaciones.txt");

        if (archivo.is_open()) {
            archivo >> n;

            cout << "\n--- CALIFICACIONES DEL ARCHIVO ---\n";

            for (int i = 0; i < n; i++) {
                archivo >> calificaciones[i];

                cout << "Calificacion " << i + 1
                     << ": " << calificaciones[i] << endl;
            }

            archivo.close();
        }
        else {
            cout << "No se pudo abrir el archivo.\n";
        }
    }
};

int main() {
    ArchivoArreglo grupo;

    grupo.capturar();
    grupo.escribir();
    grupo.leer();

    return 0;
}
