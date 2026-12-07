#include <iostream>
#include <fstream>
#include <string>

using namespace std;

class CSVArreglo {
private:
    int n;
    float* calificaciones;

public:
    CSVArreglo() {
        n = 0;
        calificaciones = NULL;
    }

    ~CSVArreglo() {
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
        ofstream archivo("calificaciones.csv");

        if (archivo.is_open()) {
            archivo << "Numero,Calificacion\n";

            for (int i = 0; i < n; i++) {
                archivo << i + 1 << ","
                        << calificaciones[i] << "\n";
            }

            archivo.close();

            cout << "\nArreglo guardado correctamente.\n";
        }
        else {
            cout << "Error al crear el archivo.\n";
        }
    }

    void leer() {
        ifstream archivo("calificaciones.csv");
        string encabezado;
        int numero;
        float calificacion;

        if (archivo.is_open()) {
            getline(archivo, encabezado);

            cout << "\n--- CALIFICACIONES DEL CSV ---\n";

            while (archivo >> numero) {
                archivo.ignore();

                if (archivo >> calificacion) {
                    cout << "Calificacion " << numero
                         << ": " << calificacion << endl;
                }
            }

            archivo.close();
        }
        else {
            cout << "No se pudo abrir el archivo.\n";
        }
    }
};

int main() {
    CSVArreglo grupo;

    grupo.capturar();
    grupo.escribir();
    grupo.leer();

    return 0;
}
