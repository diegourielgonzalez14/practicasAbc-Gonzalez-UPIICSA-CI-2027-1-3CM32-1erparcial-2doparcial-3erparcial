#include <iostream>
#include <fstream>

using namespace std;

class ArchivoArreglo {
private:
    int n;
    float* calificaciones;

public:
    ArchivoArreglo() {
        n = 0;
        calificaciones = NULL;
    }

    ~ArchivoArreglo() {
        if (calificaciones != NULL) {
            delete[] calificaciones;
            calificaciones = NULL;
        }
    }

    void capturar() {
        cout << "Cantidad de calificaciones: ";
        cin >> n;

        while (n < 1) {
            cout << "Cantidad invalida. Ingresa una cantidad mayor a 0: ";
            cin >> n;
        }

        if (calificaciones != NULL) {
            delete[] calificaciones;
        }

        calificaciones = new float[n];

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

            if (calificaciones != NULL) {
                delete[] calificaciones;
            }
            calificaciones = new float[n];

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
